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
    bool visible = true;
};

/** Nombres de los tres botones. */
QString microsoftName();
QString fdzName();
QString offlineName();

/**
 * Botón "Cuenta FDZ":
 *  - sin dirección de Drasl en launcher.json: deshabilitado, "Próximamente";
 *  - sin una cuenta Microsoft con Minecraft (AccountList::anyAccountIsValid): deshabilitado, con el aviso;
 *  - si no, habilitado.
 */
State fdzAccount(const FdzLauncherConfig& config, bool hasMinecraftAccount);

/**
 * Botón "Sin conexión":
 *  - con "sin-conexion": false en launcher.json: oculto;
 *  - si `disableWithoutMinecraftAccount` y no hay una cuenta Microsoft con Minecraft: deshabilitado, con el aviso
 *    (el asistente inicial). En "Administrar cuentas" va en false: el botón queda como en Fjord, que avisa al pulsarlo;
 *  - si no, habilitado.
 */
State offline(const FdzLauncherConfig& config, bool hasMinecraftAccount, bool disableWithoutMinecraftAccount);

}  // namespace FdzAccountButtons
