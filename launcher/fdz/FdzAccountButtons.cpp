// SPDX-License-Identifier: GPL-3.0-only
/*
 *  FDZ Launcher - estado de los botones para agregar cuentas (ver FdzAccountButtons.h)
 */

#include "FdzAccountButtons.h"

#include <QCoreApplication>

#include "minecraft/auth/AccountList.h"

namespace FdzAccountButtons {

QString microsoftName()
{
    return QCoreApplication::translate("FdzAccountButtons", "Cuenta Microsoft");
}

QString fdzName()
{
    return QCoreApplication::translate("FdzAccountButtons", "Cuenta FDZ");
}

QString offlineName()
{
    return QCoreApplication::translate("FdzAccountButtons", "Sin conexión");
}

State fdzAccount(const FdzLauncherConfig& config)
{
    const QString name = fdzName();
    if (config.drasl.isEmpty())
        return { false, QCoreApplication::translate("FdzAccountButtons", "%1: Próximamente").arg(name) };
    return { true, name };
}

State offline(const FdzLauncherConfig& config)
{
    const QString name = offlineName();
    if (!config.offlineAllowed)
        return { false, name, false };
    return { true, name };
}

bool hasPlayableAccount(const AccountList* accounts, const FdzLauncherConfig& config)
{
    for (int i = 0; i < accounts->count(); i++) {
        const auto account = accounts->at(i);
        if (account->ownsMinecraft())
            return true;
        if (config.offlineAllowed && account->accountType() == AccountType::Offline)
            return true;
    }
    return false;
}

bool hasAnyAccount(const AccountList* accounts)
{
    FdzLauncherConfig offlineAllowed;
    offlineAllowed.offlineAllowed = true;
    return hasPlayableAccount(accounts, offlineAllowed);
}

}  // namespace FdzAccountButtons
