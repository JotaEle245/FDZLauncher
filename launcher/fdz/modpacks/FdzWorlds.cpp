// SPDX-License-Identifier: GPL-3.0-only
/*
 *  FDZ Launcher - mundos que trae un pack (ver FdzWorlds.h)
 */

#include "FdzWorlds.h"

#include <QDir>
#include <QFileInfo>

#include "FileSystem.h"
#include "MMCZip.h"

namespace FdzPack {

QString worldBackupName(const QString& worldName, int index)
{
    return index <= 1 ? worldName + " (respaldo)" : worldName + " (respaldo " + QString::number(index) + ")";
}

WorldPlan planWorlds(const PackMeta& meta, const QMap<QString, QString>& previouslyInstalled, const QString& gameRoot)
{
    WorldPlan plan;
    plan.installed = previouslyInstalled;
    const QDir saves(QDir(gameRoot).absoluteFilePath("saves"));

    for (const WorldFile& world : meta.worlds) {
        const QString hex = world.sha256.hex();
        const bool exists = QFileInfo(saves.absoluteFilePath(world.name)).isDir();
        const bool known = previouslyInstalled.contains(world.name);

        if (meta.worldPolicy == WorldPolicy::FirstTime) {
            if (known)
                continue;  // ya se instaló una vez: es del jugador
            if (exists) {
                // Ya había un mundo con ese nombre: se deja y se da por instalado, para no tocarlo nunca.
                plan.installed.insert(world.name, hex);
                plan.installedChanged = true;
                continue;
            }
            plan.actions.append({ WorldAction::Kind::Install, world });
            continue;
        }

        // Reemplazar: solo cuando el pack publicó una versión nueva del mundo (o si no está).
        if (exists && previouslyInstalled.value(world.name) == hex)
            continue;
        plan.actions.append({ exists ? WorldAction::Kind::Replace : WorldAction::Kind::Install, world });
    }
    return plan;
}

bool installWorld(const WorldAction& action, const QString& zipPath, const QString& gameRoot, QString& error)
{
    const QString name = action.world.name;
    if (!isValidWorldName(name)) {
        error = QObject::tr("Nombre de mundo no válido: %1").arg(name);
        return false;
    }

    const QDir saves(QDir(gameRoot).absoluteFilePath("saves"));
    const QString target = saves.absoluteFilePath(name);
    const QString backup = saves.absoluteFilePath(worldBackupName(name));
    const QString temp = saves.absoluteFilePath(".fdz-" + name + ".tmp");

    if (!QDir().mkpath(saves.absolutePath())) {
        error = QObject::tr("No se pudo crear la carpeta de partidas.");
        return false;
    }

    // 1. Extraer a una carpeta temporal: si algo sale mal, el mundo anterior ni se enteró.
    QDir(temp).removeRecursively();
    if (!QDir().mkpath(temp)) {
        error = QObject::tr("No se pudo crear una carpeta temporal para el mundo %1.").arg(name);
        return false;
    }
    if (!MMCZip::extractDir(zipPath, temp).has_value() || !QFileInfo(QDir(temp).absoluteFilePath("level.dat")).isFile()) {
        QDir(temp).removeRecursively();
        error = QObject::tr("El mundo %1 no se pudo extraer o no es un mundo de Minecraft (falta level.dat).").arg(name);
        return false;
    }

    // 2. Respaldar el anterior. Se conservan los últimos MAX_WORLD_BACKUPS respaldos: los respaldos se corren un
    //    lugar (respaldo -> respaldo 2 -> respaldo 3) y el más viejo se aparta en una carpeta temporal que solo se
    //    borra cuando todo salió bien. Cada rename se anota para poder deshacerlo si algo falla a mitad.
    //    Nota: toda carpeta "<mundo> (respaldo N)" se trata como respaldo propio (el nombre está reservado, ver
    //    isValidWorldName), y la más vieja se descarta al rotar.
    const bool hadWorld = QFileInfo(target).isDir();
    const QString discarded = saves.absoluteFilePath(".fdz-" + name + ".old");
    QList<QPair<QString, QString>> moves;  // (origen, destino) ya realizados
    auto move = [&moves](const QString& from, const QString& to) {
        if (!QDir().rename(from, to))
            return false;
        moves.append({ from, to });
        return true;
    };
    auto undo = [&moves]() {
        for (int i = moves.size() - 1; i >= 0; --i)
            QDir().rename(moves[i].second, moves[i].first);
        moves.clear();
    };

    if (hadWorld) {
        bool ok = true;
        const QString oldest = saves.absoluteFilePath(worldBackupName(name, MAX_WORLD_BACKUPS));
        if (QFileInfo(oldest).isDir()) {
            QDir(discarded).removeRecursively();
            ok = move(oldest, discarded);
        }
        for (int i = MAX_WORLD_BACKUPS - 1; ok && i >= 1; --i) {
            const QString from = saves.absoluteFilePath(worldBackupName(name, i));
            if (QFileInfo(from).isDir())
                ok = move(from, saves.absoluteFilePath(worldBackupName(name, i + 1)));
        }
        if (ok)
            ok = move(target, backup);
        if (!ok) {
            undo();
            QDir(temp).removeRecursively();
            error = QObject::tr("No se pudo respaldar el mundo %1. ¿Está abierto el juego?").arg(name);
            return false;
        }
    }

    // 3. Poner el nuevo en su lugar; si no se puede, deshacer todo y devolver el anterior.
    if (!QDir().rename(temp, target)) {
        QDir(temp).removeRecursively();
        undo();
        error = QObject::tr("No se pudo instalar el mundo %1.").arg(name);
        return false;
    }
    QDir(discarded).removeRecursively();
    return true;
}

}  // namespace FdzPack
