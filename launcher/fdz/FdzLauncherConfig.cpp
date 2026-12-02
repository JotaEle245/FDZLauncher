// SPDX-License-Identifier: GPL-3.0-only
/*
 *  FDZ Launcher - configuración remota del launcher (ver FdzLauncherConfig.h)
 */

#include "FdzLauncherConfig.h"

#include <QDebug>
#include <QDir>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

#include "Application.h"
#include "BuildConfig.h"
#include "FileSystem.h"
#include "fdz/FdzAccountMigration.h"
#include "net/Download.h"

namespace {

FdzLauncherConfigLoader* s_instance = nullptr;

bool isServerUrl(const QString& text)
{
    const QUrl url(text, QUrl::StrictMode);
    return url.isValid() && (url.scheme() == "https" || url.scheme() == "http") && !url.host().isEmpty();
}

}  // namespace

bool FdzLauncherConfig::parse(const QByteArray& data, FdzLauncherConfig& out, QString& error)
{
    QJsonParseError parseError;
    const QJsonDocument doc = QJsonDocument::fromJson(data, &parseError);
    if (parseError.error != QJsonParseError::NoError || !doc.isObject()) {
        error = QObject::tr("La configuración del launcher no es un JSON válido.");
        return false;
    }

    const QJsonObject root = doc.object();
    const int format = root.value("formato").toInt(0);
    if (format < 1) {
        error = QObject::tr("La configuración del launcher no indica su formato.");
        return false;
    }
    if (format > kFormat) {
        error = QObject::tr("La configuración del launcher es de un formato más nuevo. Actualiza el launcher.");
        return false;
    }

    FdzLauncherConfig result;
    const QJsonObject accounts = root.value("cuentas").toObject();

    const QString drasl = accounts.value("drasl").toString().trimmed();
    if (isServerUrl(drasl))
        result.drasl = drasl;
    else if (!drasl.isEmpty())
        qWarning() << "launcher.json: la dirección de Drasl no es una URL http(s) válida, se ignora:" << drasl;

    for (const auto& value : accounts.value("drasl-anteriores").toArray()) {
        const QString previous = value.toString().trimmed();
        if (isServerUrl(previous))
            result.draslPrevious.append(previous);
        else
            qWarning() << "launcher.json: se ignora una dirección anterior de Drasl que no es válida:" << previous;
    }

    result.offlineAllowed = accounts.value("sin-conexion").toBool(true);

    out = result;
    return true;
}

// ---------------------------------------------------------------------------

FdzLauncherConfigLoader::FdzLauncherConfigLoader(QObject* parent, const QUrl& site)
    : QObject(parent), m_site(site.isEmpty() ? QUrl(BuildConfig.FDZ_PACKS_URL) : site)
{}

void FdzLauncherConfigLoader::start(QObject* parent, const QUrl& site)
{
    if (s_instance)
        return;
    s_instance = new FdzLauncherConfigLoader(parent, site);
    connect(s_instance, &QObject::destroyed, [] { s_instance = nullptr; });
    s_instance->loadCache();
    s_instance->fetch();
}

FdzLauncherConfigLoader* FdzLauncherConfigLoader::instance()
{
    return s_instance;
}

FdzLauncherConfig FdzLauncherConfigLoader::current()
{
    return s_instance ? s_instance->m_config : FdzLauncherConfig();
}

QString FdzLauncherConfigLoader::cachePath()
{
    return QDir("cache").absoluteFilePath("fdz/launcher.json");
}

void FdzLauncherConfigLoader::loadCache()
{
    try {
        FdzLauncherConfig cached;
        QString error;
        if (FdzLauncherConfig::parse(FS::read(cachePath()), cached, error))
            apply(cached, QStringLiteral("copia local"));
        else
            qWarning() << "No se pudo leer la copia local de launcher.json:" << error;
    } catch (const Exception&) {
        // no hay copia guardada: quedan los valores por defecto
    }
}

void FdzLauncherConfigLoader::fetch()
{
    QUrl url = m_site;
    QString path = url.path();
    if (!path.endsWith('/'))
        path += '/';
    url.setPath(path + "launcher.json");

    auto [download, response] = Net::Download::makeByteArray(url);
    m_response = response;

    m_job.reset(new NetJob(tr("Configuración del launcher"), APPLICATION->network()));
    m_job->addNetAction(download);
    // Se consulta en segundo plano: si falla (sin internet, 404) se sigue con la copia local sin molestar con diálogos.
    m_job->setAskRetry(false);

    connect(m_job.get(), &NetJob::succeeded, this, [this] {
        FdzLauncherConfig fresh;
        QString error;
        if (!FdzLauncherConfig::parse(*m_response, fresh, error)) {
            qWarning() << "launcher.json del sitio no se pudo leer, se sigue con la copia local:" << error;
            return;
        }
        try {
            // Solo se guarda una copia que se pudo leer; así la copia de respaldo siempre sirve.
            FS::write(cachePath(), *m_response);
        } catch (const Exception& e) {
            qWarning() << "No se pudo guardar la copia de launcher.json:" << e.cause();
        }
        apply(fresh, QStringLiteral("sitio"));
    });
    connect(m_job.get(), &NetJob::failed, this,
            [](QString reason) { qWarning() << "No se pudo consultar launcher.json, se sigue con la copia local:" << reason; });

    m_job->start();
}

void FdzLauncherConfigLoader::apply(const FdzLauncherConfig& config, const QString& origin)
{
    qInfo() << "launcher.json (" << origin << "): drasl =" << (config.drasl.isEmpty() ? QStringLiteral("(vacío)") : config.drasl)
            << ", sin-conexion =" << config.offlineAllowed;

    // Cuentas que todavía usan una dirección anterior de Drasl: se pasan a la actual cada vez que se carga.
    if (APPLICATION)
        FdzAccountMigration::migrateAll(APPLICATION->accounts(), config);

    if (config == m_config)
        return;
    m_config = config;
    emit changed();
}
