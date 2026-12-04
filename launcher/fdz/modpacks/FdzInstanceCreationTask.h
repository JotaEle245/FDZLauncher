// SPDX-License-Identifier: GPL-3.0-only
/*
 *  FDZ Launcher - crear la instancia de un modpack
 *
 *  El jugador no arma nada: al elegir un pack que no tiene, FdzInstanceCreationTask sincroniza los
 *  archivos del pack (FdzPackSyncTask) dentro de una instancia nueva y la deja lista:
 *    - versión de Minecraft y del loader (NeoForge, Forge, Fabric o Quilt) según fdz.json,
 *    - marcada como pack gestionado ("fdz") con el id y la versión del pack,
 *    - con la RAM del pack (ver memoryForPack).
 *  Las librerías y los assets del juego, y Java, se descargan en el primer arranque como en cualquier
 *  instancia. Se usa con InstanceList::wrapInstanceTask, que la mueve a su lugar al terminar.
 */

#pragma once

#include <QString>
#include <QUrl>

#include "InstanceTask.h"
#include "fdz/modpacks/FdzPackSync.h"

namespace FdzPack {

/** Componente del PackProfile para un loader de fdz.json ("neoforge" -> "net.neoforged"); vacío si no se conoce. */
QString loaderComponentUid(const QString& loaderType);

struct Memory {
    int minMb = 0;
    int maxMb = 0;
};

/**
 * RAM de la instancia: la recomendada del pack (`recommendedMb`) o, si no fija ninguna, la que el launcher
 * usaría por defecto en este PC (`defaultMaxMb`); nunca menos que el mínimo del pack. La recomendada no pasa
 * del 75% de la RAM del PC (`totalRamMb`, 0 si no se conoce), para no dejar sin memoria al sistema. La mínima
 * de la JVM es la de siempre (512 MB) salvo que el máximo sea menor.
 *
 * Mientras el jugador no elija la suya (FdzMemoryDialog), cada actualización le vuelve a aplicar esta RAM.
 */
Memory memoryForPack(int packMinMb, int defaultMaxMb, int recommendedMb = 0, int totalRamMb = 0);

/** RAM máxima tras actualizar el pack, si el jugador eligió la suya: se respeta, salvo que el pack ahora pida más. */
int maxMemoryAfterUpdate(int currentMaxMb, int packMinMb);

/**
 * Si la RAM de una instancia con la memoria personalizada es del jugador (y la recomendada del pack no debe pisarla).
 * `flagged`: marcada como elegida en FdzMemoryDialog. `lastAppliedMb`: último máximo que puso el launcher
 * ("FdzRamAplicada", 0 si nunca se registró, como en instancias anteriores a la recomendada). `legacyMaxMb`: la RAM
 * que el pack le daba antes de la recomendada; solo se usa cuando no hay registro.
 */
bool ramIsPlayersChoice(bool flagged, int currentMaxMb, int lastAppliedMb, int legacyMaxMb);

/**
 * RAM máxima que el jugador puede elegir: entre el mínimo del pack y la RAM del PC (si no se conoce, sin
 * tope). Si el PC tiene menos que el mínimo del pack, manda el mínimo.
 */
int clampMemory(int requestedMb, int packMinMb, int totalRamMb);

}  // namespace FdzPack

class FdzInstanceCreationTask : public InstanceTask {
    Q_OBJECT
   public:
    /** `packFolder` es `<sitio>/packs/<id>/` (FdzPackIndex::packUrl). */
    FdzInstanceCreationTask(const QString& packId, const QUrl& packFolder);
    ~FdzInstanceCreationTask() override = default;

    bool canAbort() const override { return true; }
    bool abort() override;

   protected:
    void executeTask() override;

   private:
    void onSynced();

    QString m_packId;
    QUrl m_packFolder;
    shared_qobject_ptr<FdzPackSyncTask> m_sync;
};
