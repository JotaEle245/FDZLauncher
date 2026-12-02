// SPDX-License-Identifier: GPL-3.0-only
/*
 *  FDZ Launcher - estado de los botones para agregar cuentas
 *
 *  Lo usan "Administrar cuentas" (AccountListPage) y el asistente inicial, para que los botones se vean igual en
 *  los dos lugares. Solo decide texto y si el botón está habilitado; no toca la red ni las cuentas.
 *
 *  A diferencia de Fjord, ninguno de los tres botones exige antes una cuenta Microsoft con Minecraft, y las cuentas
 *  sin conexión juegan normal (no en modo Demo).
 */

#pragma once

#include <QString>

class AccountList;

namespace FdzAccountButtons {

struct State {
    bool enabled = true;
    QString text;
};

/** Nombres de los tres botones. */
QString microsoftName();
QString fdzName();
QString offlineName();

/** Dirección del servidor Drasl de la Cuenta FDZ (BuildConfig.FDZ_DRASL_URL); vacía si todavía no hay. */
QString draslUrl();

/**
 * Botón "Cuenta FDZ":
 *  - sin dirección de Drasl en la compilación: deshabilitado, "Próximamente";
 *  - si no, habilitado.
 */
State fdzAccount(const QString& drasl);

/**
 * Si hay alguna cuenta con la que se pueda jugar: una con Minecraft (Microsoft o Cuenta FDZ) o una sin conexión.
 * Reemplaza a AccountList::anyAccountIsValid, que solo cuenta las que tienen Minecraft.
 */
bool hasPlayableAccount(const AccountList* accounts);

}  // namespace FdzAccountButtons
