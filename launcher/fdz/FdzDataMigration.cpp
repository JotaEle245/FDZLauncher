// SPDX-License-Identifier: GPL-3.0-only
/*
 *  Epoch Launcher - migración de la carpeta de datos de FDZ Launcher
 */

#include "FdzDataMigration.h"

#include <QDebug>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSaveFile>

#include "FileSystem.h"

namespace FdzDataMigration {

QString legacyDataPath(const QString& dataPath)
{
    return FS::PathCombine(QFileInfo(QDir::cleanPath(dataPath)).absolutePath(), LEGACY_DIR_NAME);
}

bool rewritePaths(const QString& filePath, const QString& oldRoot, const QString& newRoot)
{
    QFile in(filePath);
    if (!in.open(QIODevice::ReadOnly))
        return false;
    const QString original = QString::fromUtf8(in.readAll());
    in.close();

    const QString oldFwd = QDir::fromNativeSeparators(QDir::cleanPath(oldRoot));
    const QString newFwd = QDir::fromNativeSeparators(QDir::cleanPath(newRoot));

    QString text = original;
    // (a) forma escapada del INI (dos barras invertidas), (b) una barra invertida, (c) barras normales
    QString oldEsc = oldFwd;
    QString newEsc = newFwd;
    oldEsc.replace('/', QStringLiteral("\\\\"));
    newEsc.replace('/', QStringLiteral("\\\\"));
    text.replace(oldEsc, newEsc, Qt::CaseInsensitive);

    QString oldBack = oldFwd;
    QString newBack = newFwd;
    oldBack.replace('/', QStringLiteral("\\"));
    newBack.replace('/', QStringLiteral("\\"));
    text.replace(oldBack, newBack, Qt::CaseInsensitive);

    text.replace(oldFwd, newFwd, Qt::CaseInsensitive);

    if (text == original)
        return true;

    QSaveFile out(filePath);
    if (!out.open(QIODevice::WriteOnly))
        return false;
    out.write(text.toUtf8());
    return out.commit();
}

Result migrate(const QString& legacyPath, const QString& dataPath, const QString& configFile, QString* error)
{
    const QString legacyClean = QDir::cleanPath(legacyPath);
    const QString dataClean = QDir::cleanPath(dataPath);

    if (legacyClean.compare(dataClean, Qt::CaseInsensitive) == 0 || !QFileInfo(legacyClean).isDir())
        return Result::NothingToDo;

    if (QDir(dataClean).exists()) {
        if (!QDir(dataClean).isEmpty()) {
            qWarning() << "No se migra la carpeta de datos anterior" << legacyClean << "porque la nueva ya tiene contenido:" << dataClean;
            return Result::NothingToDo;
        }
        QDir().rmdir(dataClean);
    }

    if (!QDir().rename(legacyClean, dataClean)) {
        if (error)
            *error = QStringLiteral("no se pudo renombrar la carpeta");
        return Result::Failed;
    }

    const QDir data(dataClean);

    const QString legacyConfig = data.filePath(LEGACY_CONFIG_FILE);
    if (QFile::exists(legacyConfig)) {
        if (!rewritePaths(legacyConfig, legacyClean, dataClean))
            qWarning() << "No se pudieron corregir las rutas de" << legacyConfig;
        if (configFile != LEGACY_CONFIG_FILE && !data.exists(configFile)) {
            if (!QFile::rename(legacyConfig, data.filePath(configFile)))
                qWarning() << "No se pudo renombrar" << legacyConfig;
        }
    }

    if (data.exists(LEGACY_UPDATE_CONFIG_FILE) && !data.exists(UPDATE_CONFIG_FILE)) {
        if (!QFile::rename(data.filePath(LEGACY_UPDATE_CONFIG_FILE), data.filePath(UPDATE_CONFIG_FILE)))
            qWarning() << "No se pudo renombrar" << LEGACY_UPDATE_CONFIG_FILE;
    }

    const QDir instances(data.filePath(QStringLiteral("instances")));
    for (const QString& name : instances.entryList(QDir::Dirs | QDir::NoDotAndDotDot)) {
        const QString cfg = instances.filePath(name + QStringLiteral("/instance.cfg"));
        if (QFile::exists(cfg) && !rewritePaths(cfg, legacyClean, dataClean))
            qWarning() << "No se pudieron corregir las rutas de" << cfg;
    }

    qInfo() << "Epoch Launcher: datos migrados de" << legacyClean << "a" << dataClean;
    return Result::Migrated;
}

}  // namespace FdzDataMigration
