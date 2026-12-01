// SPDX-License-Identifier: GPL-3.0-only
/*
 *  FDZ Launcher - estado de los botones para agregar cuentas (ver FdzAccountButtons.h)
 */

#include "FdzAccountButtons.h"

#include <QCoreApplication>

namespace FdzAccountButtons {

namespace {

QString needsMinecraftAccount(const QString& name)
{
    return QCoreApplication::translate("FdzAccountButtons", "%1: Primero agrega una cuenta Microsoft con Minecraft").arg(name);
}

}  // namespace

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

State fdzAccount(const FdzLauncherConfig& config, bool hasMinecraftAccount)
{
    const QString name = fdzName();
    if (config.drasl.isEmpty())
        return { false, QCoreApplication::translate("FdzAccountButtons", "%1: Próximamente").arg(name) };
    if (!hasMinecraftAccount)
        return { false, needsMinecraftAccount(name) };
    return { true, name };
}

State offline(const FdzLauncherConfig& config, bool hasMinecraftAccount, bool disableWithoutMinecraftAccount)
{
    const QString name = offlineName();
    if (!config.offlineAllowed)
        return { false, name, false };
    if (disableWithoutMinecraftAccount && !hasMinecraftAccount)
        return { false, needsMinecraftAccount(name) };
    return { true, name };
}

}  // namespace FdzAccountButtons
