// SPDX-License-Identifier: GPL-3.0-only
/*
 *  FDZ Launcher - estado de los botones para agregar cuentas (ver FdzAccountButtons.h)
 */

#include "FdzAccountButtons.h"

#include <QCoreApplication>

#include "BuildConfig.h"
#include "minecraft/auth/AccountList.h"

namespace FdzAccountButtons {

QString microsoftName()
{
    return QCoreApplication::translate("FdzAccountButtons", "Cuenta Microsoft");
}

QString fdzName()
{
    return QCoreApplication::translate("FdzAccountButtons", "Cuenta Epoch");
}

QString offlineName()
{
    return QCoreApplication::translate("FdzAccountButtons", "Sin conexión");
}

QString draslUrl()
{
    return BuildConfig.FDZ_DRASL_URL.trimmed();
}

State fdzAccount(const QString& drasl)
{
    const QString name = fdzName();
    if (drasl.isEmpty())
        return { false, QCoreApplication::translate("FdzAccountButtons", "%1: Próximamente").arg(name) };
    return { true, name };
}

bool hasPlayableAccount(const AccountList* accounts)
{
    for (int i = 0; i < accounts->count(); i++) {
        const auto account = accounts->at(i);
        if (account->ownsMinecraft() || account->accountType() == AccountType::Offline)
            return true;
    }
    return false;
}

}  // namespace FdzAccountButtons
