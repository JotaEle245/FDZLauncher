// SPDX-License-Identifier: GPL-3.0-only
/*
 *  FDZ Launcher - migración de la dirección de Drasl
 *
 *  Si el servidor de la Cuenta FDZ cambia de dirección, launcher.json pone la nueva en `drasl` y las viejas en
 *  `drasl-anteriores`. Al cargar launcher.json, toda cuenta authlib-injector que use una dirección anterior pasa
 *  a la nueva.
 *
 *  Las cuentas authlib-injector no guardan la dirección tal como se escribió, sino la de la API que anuncia el
 *  servidor (en Drasl, `<dirección>/authlib-injector`), y de ella derivan authserver, api, sessionserver y
 *  minecraftservices. Por eso se compara el comienzo de la URL y se cambia ese comienzo en las cinco.
 */

#pragma once

#include <QString>
#include <QStringList>

struct AccountData;
class AccountList;
struct FdzLauncherConfig;

namespace FdzAccountMigration {

/**
 * Pasa una cuenta authlib-injector de una dirección de `previous` a `current`. Devuelve true si la cambió.
 * No toca cuentas de otro tipo ni de otros servidores. Borra los metadatos guardados del servidor para que se
 * vuelvan a pedir a la dirección nueva.
 */
bool migrate(AccountData& data, const QString& current, const QStringList& previous);

/** Aplica migrate() a todas las cuentas de `accounts`, lo registra en el log y guarda la lista si cambió algo. */
int migrateAll(AccountList* accounts, const FdzLauncherConfig& config);

}  // namespace FdzAccountMigration
