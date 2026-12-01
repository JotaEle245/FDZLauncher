// SPDX-License-Identifier: GPL-3.0-only
/*
 *  FDZ Launcher - estado de los botones para agregar cuentas
 *
 *  Lo usan "Administrar cuentas" (AccountListPage) y el asistente inicial, para que los botones se vean igual en
 *  los dos lugares. Solo decide texto y si el botón está habilitado; no toca la red ni las cuentas.
 */

#pragma once

#include <QString>

#include "fdz/FdzLauncherConfig.h"

namespace FdzAccountButtons {

struct State {
    bool enabled = true;
    QString text;
};

/**
 * Botón "Cuenta FDZ":
 *  - sin dirección de Drasl en launcher.json: deshabilitado, "Próximamente";
 *  - sin una cuenta Microsoft con Minecraft (AccountList::anyAccountIsValid): deshabilitado, con el aviso;
 *  - si no, habilitado.
 */
State fdzAccount(const FdzLauncherConfig& config, bool hasMinecraftAccount);

}  // namespace FdzAccountButtons
