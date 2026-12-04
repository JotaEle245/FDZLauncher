// SPDX-License-Identifier: GPL-3.0-only
/*
 *  FDZ Launcher - memoria (RAM) de un modpack cerrado (ver FdzMemoryDialog.h)
 */

#include "FdzMemoryDialog.h"

#include <QDialogButtonBox>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <algorithm>

#include "BaseInstance.h"
#include "FileSystem.h"
#include "HardwareInfo.h"
#include "SysInfo.h"
#include "fdz/modpacks/FdzInstanceCreationTask.h"
#include "fdz/modpacks/FdzPackState.h"
#include "fdz/ui/FdzMemoryInput.h"
#include "settings/SettingsObject.h"

namespace {
constexpr int kStepMb = 256;

FdzPack::InstalledState installedState(BaseInstance* instance)
{
    FdzPack::InstalledState state;
    FdzPack::InstalledState::load(FS::PathCombine(instance->instanceRoot(), "fdz-estado.json"), state);
    return state;
}
}  // namespace

FdzMemoryDialog::FdzMemoryDialog(BaseInstance* instance, QWidget* parent) : QDialog(parent), m_instance(instance)
{
    setWindowTitle(tr("Memoria RAM de %1").arg(instance->name()));

    const FdzPack::InstalledState state = installedState(instance);
    m_packMinMb = state.ramMinimumMb();
    m_recommendedMb = state.ramRecommendedMb();
    const int packMin = m_packMinMb;
    const int totalRam = static_cast<int>(HardwareInfo::totalRamMiB());
    const int current = instance->settings()->get("MaxMemAlloc").toInt();
    const int highest = totalRam > 0 ? std::max(totalRam, packMin) : std::max(current, std::max(packMin, 16384));

    auto* layout = new QVBoxLayout(this);

    QString text =
        tr("Cuánta memoria (RAM) puede usar el juego. Más memoria no siempre es mejor: si le das casi toda la de tu PC, "
           "el resto del sistema se queda corto.");
    if (packMin > 0)
        text += "\n\n" + tr("Este modpack necesita al menos %1.").arg(FdzMemoryUnits::format(packMin));
    if (m_recommendedMb > 0)
        text += "\n" + tr("El modpack recomienda %1.").arg(FdzMemoryUnits::format(m_recommendedMb));
    if (totalRam > 0)
        text += "\n" + tr("Tu PC tiene %1.").arg(FdzMemoryUnits::format(totalRam));
    auto* label = new QLabel(text, this);
    label->setWordWrap(true);
    layout->addWidget(label);

    m_maxMemory = new FdzMemoryInput(this);
    m_maxMemory->setRange(packMin, highest);
    m_maxMemory->setSingleStep(kStepMb);
    m_maxMemory->setValue(FdzPack::clampMemory(current, packMin, totalRam));
    m_initialMb = m_maxMemory->value();
    m_storedMb = current;
    layout->addWidget(m_maxMemory);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    auto* recommended = buttons->addButton(tr("Usar la recomendada"), QDialogButtonBox::ResetRole);
    if (m_recommendedMb > 0) {
        recommended->setToolTip(tr("Vuelve a la RAM del modpack: si el modpack la cambia, se te actualiza sola."));
    } else {
        recommended->setEnabled(false);
        recommended->setToolTip(tr("Este modpack no define una RAM recomendada."));
    }
    connect(recommended, &QPushButton::clicked, this, [this] {
        useRecommended();
        accept();
    });
    connect(buttons, &QDialogButtonBox::accepted, this, [this] {
        save();
        accept();
    });
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout->addWidget(buttons);
}

void FdzMemoryDialog::save()
{
    const int max = m_maxMemory->value();
    auto* settings = m_instance->settings();
    if (max == m_initialMb) {
        if (max != m_storedMb) {
            // El valor guardado estaba fuera de rango: se guarda el ajustado, sin contarlo como elección.
            const bool wasApplied = settings->get("FdzRamAplicada").toInt() == m_storedMb;
            settings->set("MaxMemAlloc", max);
            settings->set("MinMemAlloc", std::min(settings->get("MinMemAlloc").toInt(), max));
            if (wasApplied)
                settings->set("FdzRamAplicada", max);
        }
        return;  // aceptar sin cambiar nada no cuenta como elegir la RAM
    }

    // Desde ahora la RAM es del jugador: la recomendada del pack ya no se le aplica.
    settings->set("FdzRamElegida", true);
    settings->set("OverrideMemory", true);
    settings->set("MaxMemAlloc", max);
    settings->set("MinMemAlloc", std::min(settings->get("MinMemAlloc").toInt(), max));
}

void FdzMemoryDialog::useRecommended()
{
    const FdzPack::Memory memory =
        FdzPack::memoryForPack(m_packMinMb, SysInfo::defaultMaxJvmMem(), m_recommendedMb, static_cast<int>(HardwareInfo::totalRamMiB()));
    auto* settings = m_instance->settings();
    settings->set("FdzRamElegida", false);
    settings->set("OverrideMemory", true);
    settings->set("MinMemAlloc", memory.minMb);
    settings->set("MaxMemAlloc", memory.maxMb);
    settings->set("FdzRamAplicada", memory.maxMb);
}

void FdzMemoryDialog::edit(BaseInstance* instance, QWidget* parent)
{
    FdzMemoryDialog dialog(instance, parent);
    dialog.exec();
}
