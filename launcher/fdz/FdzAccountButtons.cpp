// SPDX-License-Identifier: GPL-3.0-only
/*
 *  FDZ Launcher - estado de los botones para agregar cuentas (ver FdzAccountButtons.h)
 */

#include "FdzAccountButtons.h"

#include <QCoreApplication>

namespace FdzAccountButtons {

State fdzAccount(const FdzLauncherConfig& config, bool hasMinecraftAccount)
{
    const QString name = QCoreApplication::translate("FdzAccountButtons", "Cuenta FDZ");
    if (config.drasl.isEmpty())
        return { false, QCoreApplication::translate("FdzAccountButtons", "%1: Próximamente").arg(name) };
    if (!hasMinecraftAccount)
        return { false,
                 QCoreApplication::translate("FdzAccountButtons", "%1: Primero agrega una cuenta Microsoft con Minecraft").arg(name) };
    return { true, name };
}

}  // namespace FdzAccountButtons
