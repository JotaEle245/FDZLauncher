// SPDX-License-Identifier: GPL-3.0-only
/*
 *  FDZ Launcher - estado de los botones para agregar cuentas
 *
 *  Lo usan "Administrar cuentas" (AccountListPage) y el asistente inicial, para que los botones se vean igual en
 *  los dos lugares. Solo decide texto y si el botón está habilitado; no toca la red ni las cuentas.
 *
 *  A diferencia de Fjord, ninguno de los tres botones exige antes una cuenta Microsoft con Minecraft.
 */

#pragma once

#include <QString>

#include "fdz/FdzLauncherConfig.h"

class AccountList;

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
 *  - si no, habilitado.
 */
State fdzAccount(const FdzLauncherConfig& config);

/**
 * Botón "Sin conexión":
 *  - con "sin-conexion": false en launcher.json: oculto;
 *  - si no, habilitado.
 */
State offline(const FdzLauncherConfig& config);

/**
 * Si hay alguna cuenta con la que se pueda jugar: una con Minecraft (Microsoft o Cuenta FDZ) o, si launcher.json
 * las permite, una sin conexión. Reemplaza a AccountList::anyAccountIsValid, que solo cuenta las que tienen Minecraft.
 */
bool hasPlayableAccount(const AccountList* accounts, const FdzLauncherConfig& config);

/**
 * Si hay alguna de las tres cuentas (Microsoft o Cuenta FDZ con Minecraft, o una sin conexión), aunque launcher.json
 * desactive las sin conexión. Decide si el asistente inicial pide una cuenta: con una sin conexión desactivada no se
 * vuelve a pedir; el aviso sale al pulsar Jugar (Application::launch).
 */
bool hasAnyAccount(const AccountList* accounts);

}  // namespace FdzAccountButtons
