// SPDX-License-Identifier: GPL-3.0-only
/*
 *  Epoch Launcher - migración de la carpeta de datos de FDZ Launcher
 *
 *  Epoch Launcher se llamaba FDZ Launcher. Al primer arranque, si existe la carpeta de datos vieja
 *  (%APPDATA%\FDZLauncher) y la nueva no tiene datos, se renombra la carpeta entera y se corrigen las rutas
 *  absolutas que quedaron apuntando a la carpeta vieja.
 */

#pragma once

#include <QString>

namespace FdzDataMigration {

inline const QString LEGACY_DIR_NAME = QStringLiteral("FDZLauncher");
inline const QString LEGACY_CONFIG_FILE = QStringLiteral("fdzlauncher.cfg");
inline const QString LEGACY_UPDATE_CONFIG_FILE = QStringLiteral("fdzlauncher_update.cfg");
inline const QString UPDATE_CONFIG_FILE = QStringLiteral("epochlauncher_update.cfg");

// Skipped: la carpeta anterior existe pero el destino ya tiene datos, así que no se migró (hay que avisar al usuario).
enum class Result { NothingToDo, Migrated, Skipped, Failed };

// <carpeta padre de dataPath>/FDZLauncher
QString legacyDataPath(const QString& dataPath);

// Mueve legacyPath a dataPath. Si hay algo que impide migrar sin riesgo (no existe, misma ruta, el destino ya tiene
// datos) no hace nada.
Result migrate(const QString& legacyPath, const QString& dataPath, const QString& configFile, QString* error);

// Reemplaza oldRoot por newRoot (solo como ruta completa, no como prefijo de otro nombre) en un archivo de texto (formas "/", "\" y "\\" de
// los separadores). Devuelve false solo si falla la lectura o la escritura.
bool rewritePaths(const QString& filePath, const QString& oldRoot, const QString& newRoot);

}  // namespace FdzDataMigration
