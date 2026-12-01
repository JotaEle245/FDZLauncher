// SPDX-License-Identifier: GPL-3.0-only
/*
 *  FDZ Launcher - configuración remota del launcher (`launcher.json`)
 *
 *  Vive en la raíz del sitio de modpacks (BuildConfig.FDZ_PACKS_URL + `launcher.json`) y se edita a mano:
 *
 *    {
 *      "formato": 1,
 *      "cuentas": {
 *        "drasl": "https://drasl.ejemplo.com/",
 *        "drasl-anteriores": ["https://viejo.ejemplo.com/"],
 *        "sin-conexion": true
 *      }
 *    }
 *
 *  - `drasl`: servidor de la "Cuenta FDZ" (authlib-injector). Vacío: la Cuenta FDZ todavía no está disponible.
 *  - `drasl-anteriores`: direcciones que tuvo el servidor; las cuentas que las usen se pasan a `drasl`.
 *  - `sin-conexion`: si se permiten las cuentas sin conexión.
 *
 *  Se lee al iniciar, en segundo plano. Primero se usa la copia local (la última que se pudo leer) y después la del
 *  sitio, así funciona sin internet. Sin archivo ni copia: `drasl` vacío y `sin-conexion` true.
 *
 *  La lectura (FdzLauncherConfig::parse) no toca la red ni el disco, así que se prueba sola.
 */

#pragma once

#include <QObject>
#include <QString>
#include <QStringList>
#include <QUrl>

#include "net/NetJob.h"

struct FdzLauncherConfig {
    /** Versión del formato de launcher.json que entiende este launcher. */
    static constexpr int kFormat = 1;

    QString drasl;              // dirección del servidor Drasl; vacía si no hay o no es una URL http(s) válida
    QStringList draslPrevious;  // direcciones anteriores del servidor (solo las válidas)
    bool offlineAllowed = true;

    /**
     * Lee un launcher.json. Falla (false y `error` en español) si no es JSON, si falta el formato o si es de una
     * versión más nueva; en ese caso `out` no se toca. Los campos que falten o estén mal toman el valor por defecto.
     */
    static bool parse(const QByteArray& data, FdzLauncherConfig& out, QString& error);

    bool operator==(const FdzLauncherConfig& other) const
    {
        return drasl == other.drasl && draslPrevious == other.draslPrevious && offlineAllowed == other.offlineAllowed;
    }
    bool operator!=(const FdzLauncherConfig& other) const { return !(*this == other); }
};

/**
 * Carga launcher.json y lo mantiene disponible para toda la aplicación. Se crea una vez al iniciar
 * (FdzLauncherConfigLoader::start); mientras no exista, current() devuelve los valores por defecto.
 */
class FdzLauncherConfigLoader : public QObject {
    Q_OBJECT
   public:
    /** Crea el cargador (una sola vez), aplica la copia local y consulta el sitio en segundo plano. */
    static void start(QObject* parent, const QUrl& site = QUrl());

    /** El cargador de la aplicación, o nullptr si todavía no se inició. */
    static FdzLauncherConfigLoader* instance();

    /** La configuración vigente (los valores por defecto si no se inició o no hay datos). */
    static FdzLauncherConfig current();

    const FdzLauncherConfig& config() const { return m_config; }

   signals:
    /** La configuración cambió (llegó la copia local o la del sitio con valores distintos). */
    void changed();

   private:
    FdzLauncherConfigLoader(QObject* parent, const QUrl& site);

    static QString cachePath();
    void loadCache();
    void fetch();
    void apply(const FdzLauncherConfig& config, const QString& origin);

    QUrl m_site;
    FdzLauncherConfig m_config;
    NetJob::Ptr m_job;
    QByteArray* m_response = nullptr;
};
