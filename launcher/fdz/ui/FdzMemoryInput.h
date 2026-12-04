// SPDX-License-Identifier: GPL-3.0-only
/*
 *  FDZ Launcher - campo de memoria (RAM) con selector de unidad MB/GB
 *
 *  Tiene la misma API que un QSpinBox pero el valor siempre se expone en MB; la unidad es solo de presentación.
 */

#pragma once

#include <QString>
#include <QWidget>

class QDoubleSpinBox;
class QComboBox;

namespace FdzMemoryUnits {
enum class Unit { MB, GB };
constexpr int MB_PER_GB = 1024;

/** MB: mb; GB: mb / 1024.0 */
double toDisplay(int mb, Unit unit);
/** MB: qRound(value); GB: qRound(value * MB_PER_GB) */
int fromDisplay(double value, Unit unit);
/** "<n> GB" si mb >= 1024 (como mucho 1 decimal, sin ",0"); si no "<n> MB". */
QString format(int mb);
}  // namespace FdzMemoryUnits

class FdzMemoryInput : public QWidget {
    Q_OBJECT
   public:
    explicit FdzMemoryInput(QWidget* parent = nullptr);

    /** Siempre en MB. */
    int value() const;
    void setValue(int mb);
    void setRange(int minMb, int maxMb);
    void setMinimum(int mb);
    void setMaximum(int mb);
    /** Paso en modo MB; en GB el paso es siempre 0.5. */
    void setSingleStep(int mb);
    FdzMemoryUnits::Unit unit() const;

   public slots:
    void setUnit(FdzMemoryUnits::Unit unit);

   signals:
    void valueChanged(int mb);
    void unitChanged(FdzMemoryUnits::Unit unit);

   private:
    void refreshSpinBox();
    void applyLimits();

    QDoubleSpinBox* m_spinBox = nullptr;
    QComboBox* m_unitBox = nullptr;
    int m_valueMb = 0;
    int m_minMb = 0;
    int m_maxMb = 1048576;
    int m_stepMb = 128;
    FdzMemoryUnits::Unit m_unit = FdzMemoryUnits::Unit::GB;
};
