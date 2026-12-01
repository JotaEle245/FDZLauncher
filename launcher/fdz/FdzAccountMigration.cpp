// SPDX-License-Identifier: GPL-3.0-only
/*
 *  FDZ Launcher - migración de la dirección de Drasl (ver FdzAccountMigration.h)
 */

#include "FdzAccountMigration.h"

#include <QDebug>

#include "fdz/FdzLauncherConfig.h"
#include "minecraft/auth/AccountData.h"
#include "minecraft/auth/AccountList.h"
#include "minecraft/auth/MinecraftAccount.h"

namespace {

// Igual que al crear la cuenta (AuthlibInjectorLoginDialog::fixUrl): sin espacios y sin '/' al final.
QString normalize(const QString& url)
{
    QString fixed = url.trimmed();
    while (fixed.endsWith('/'))
        fixed.chop(1);
    return fixed;
}

// `url` es `base` o algo dentro de `base` (no basta con que empiece igual: "https://a.com" no incluye "https://a.com.ar").
bool isUnder(const QString& url, const QString& base)
{
    if (base.isEmpty())
        return false;
    if (url.compare(base, Qt::CaseInsensitive) == 0)
        return true;
    return url.startsWith(base + '/', Qt::CaseInsensitive);
}

void rebase(QString& url, const QString& from, const QString& to)
{
    if (isUnder(url, from))
        url = to + url.mid(from.size());
}

}  // namespace

namespace FdzAccountMigration {

bool migrate(AccountData& data, const QString& current, const QStringList& previous)
{
    if (data.type != AccountType::AuthlibInjector)
        return false;
    const QString to = normalize(current);
    if (to.isEmpty())
        return false;

    for (const QString& old : previous) {
        const QString from = normalize(old);
        if (from.isEmpty() || from.compare(to, Qt::CaseInsensitive) == 0 || !isUnder(data.customAuthlibInjectorUrl, from))
            continue;

        rebase(data.customAuthlibInjectorUrl, from, to);
        rebase(data.customAuthServerUrl, from, to);
        rebase(data.customAccountServerUrl, from, to);
        rebase(data.customSessionServerUrl, from, to);
        rebase(data.customServicesServerUrl, from, to);
        // Los metadatos son del servidor viejo; vacíos, la cuenta los vuelve a pedir al refrescarse.
        data.authlibInjectorMetadata.clear();
        return true;
    }
    return false;
}

int migrateAll(AccountList* accounts, const FdzLauncherConfig& config)
{
    if (!accounts || config.drasl.isEmpty() || config.draslPrevious.isEmpty())
        return 0;

    int migrated = 0;
    for (int i = 0; i < accounts->count(); ++i) {
        const MinecraftAccountPtr account = accounts->at(i);
        const QString before = account->accountData()->customAuthlibInjectorUrl;
        if (!migrate(*account->accountData(), config.drasl, config.draslPrevious))
            continue;
        qInfo() << "Cuenta FDZ: la cuenta" << account->accountDisplayString() << "pasa de" << before << "a"
                << account->accountData()->customAuthlibInjectorUrl;
        emit account->changed();  // actualiza la lista en pantalla
        ++migrated;
    }
    if (migrated > 0 && !accounts->saveList())
        qWarning() << "Cuenta FDZ: no se pudo guardar la lista de cuentas después de cambiar la dirección de Drasl.";
    return migrated;
}

}  // namespace FdzAccountMigration
