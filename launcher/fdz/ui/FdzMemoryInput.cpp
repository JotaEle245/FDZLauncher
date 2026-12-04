// SPDX-License-Identifier: GPL-3.0-only
/*
 *  FDZ Launcher - campo de memoria (RAM) con selector de unidad MB/GB (ver FdzMemoryInput.h)
 */

#include "FdzMemoryInput.h"

#include <QComboBox>
#include <QCoreApplication>
#include <QDoubleSpinBox>
#include <QHBoxLayout>
#include <QLocale>
#include <QSignalBlocker>
#include <algorithm>

namespace {
QString trimZeros(QString text, const QLocale& locale)
{
    const QString point = locale.decimalPoint();
    if (text.contains(point)) {
        while (text.endsWith('0'))
            text.chop(1);
        if (text.endsWith(point))
            text.chop(point.size());
    }
    return text;
}

class TrimmedDoubleSpinBox : public QDoubleSpinBox {
   public:
    using QDoubleSpinBox::QDoubleSpinBox;

    QString textFromValue(double value) const override { return trimZeros(locale().toString(value, 'f', decimals()), locale()); }
};
}  // namespace

namespace FdzMemoryUnits {
double toDisplay(int mb, Unit unit)
{
    return unit == Unit::GB ? mb / static_cast<double>(MB_PER_GB) : mb;
}

int fromDisplay(double value, Unit unit)
{
    return unit == Unit::GB ? qRound(value * MB_PER_GB) : qRound(value);
}

QString format(int mb)
{
    if (mb >= MB_PER_GB) {
        QLocale locale;
        return trimZeros(locale.toString(mb / static_cast<double>(MB_PER_GB), 'f', 1), locale) + " " +
               QCoreApplication::translate("FdzMemoryUnits", "GB");
    }
    return QString::number(mb) + " " + QCoreApplication::translate("FdzMemoryUnits", "MB");
}
}  // namespace FdzMemoryUnits

using FdzMemoryUnits::Unit;

FdzMemoryInput::FdzMemoryInput(QWidget* parent) : QWidget(parent)
{
    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    m_spinBox = new TrimmedDoubleSpinBox(this);
    m_unitBox = new QComboBox(this);
    m_unitBox->addItem(QCoreApplication::translate("FdzMemoryUnits", "MB"), int(Unit::MB));
    m_unitBox->addItem(QCoreApplication::translate("FdzMemoryUnits", "GB"), int(Unit::GB));
    m_unitBox->setCurrentIndex(m_unitBox->findData(int(m_unit)));

    layout->addWidget(m_spinBox, 1);
    layout->addWidget(m_unitBox);

    setFocusProxy(m_spinBox);
    setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);

    connect(m_spinBox, &QDoubleSpinBox::valueChanged, this, [this](double v) {
        const int mb = std::clamp(FdzMemoryUnits::fromDisplay(v, m_unit), m_minMb, m_maxMb);
        if (mb != m_valueMb) {
            m_valueMb = mb;
            emit valueChanged(mb);
        }
    });
    connect(m_unitBox, &QComboBox::currentIndexChanged, this, [this] { setUnit(static_cast<Unit>(m_unitBox->currentData().toInt())); });

    refreshSpinBox();
}

int FdzMemoryInput::value() const
{
    return m_valueMb;
}

FdzMemoryUnits::Unit FdzMemoryInput::unit() const
{
    return m_unit;
}

void FdzMemoryInput::setValue(int mb)
{
    mb = std::clamp(mb, m_minMb, m_maxMb);
    const bool changed = mb != m_valueMb;
    m_valueMb = mb;
    refreshSpinBox();
    if (changed)
        emit valueChanged(mb);
}

void FdzMemoryInput::applyLimits()
{
    if (m_maxMb < m_minMb)
        m_maxMb = m_minMb;
    const int mb = std::clamp(m_valueMb, m_minMb, m_maxMb);
    const bool changed = mb != m_valueMb;
    m_valueMb = mb;
    refreshSpinBox();
    if (changed)
        emit valueChanged(mb);
}

void FdzMemoryInput::setRange(int minMb, int maxMb)
{
    m_minMb = minMb;
    m_maxMb = maxMb;
    applyLimits();
}

void FdzMemoryInput::setMinimum(int mb)
{
    m_minMb = mb;
    applyLimits();
}

void FdzMemoryInput::setMaximum(int mb)
{
    m_maxMb = mb;
    applyLimits();
}

void FdzMemoryInput::setSingleStep(int mb)
{
    m_stepMb = mb;
    refreshSpinBox();
}

void FdzMemoryInput::setUnit(Unit unit)
{
    if (unit == m_unit)
        return;
    m_unit = unit;
    {
        const QSignalBlocker blocker(m_unitBox);
        m_unitBox->setCurrentIndex(m_unitBox->findData(int(unit)));
    }
    refreshSpinBox();
    emit unitChanged(unit);
}

void FdzMemoryInput::refreshSpinBox()
{
    const QSignalBlocker blocker(m_spinBox);
    if (m_unit == Unit::MB) {
        m_spinBox->setDecimals(0);
        m_spinBox->setRange(m_minMb, m_maxMb);
        m_spinBox->setSingleStep(m_stepMb);
    } else {
        m_spinBox->setDecimals(4);
        m_spinBox->setRange(FdzMemoryUnits::toDisplay(m_minMb, Unit::GB), FdzMemoryUnits::toDisplay(m_maxMb, Unit::GB));
        m_spinBox->setSingleStep(0.5);
    }
    m_spinBox->setValue(FdzMemoryUnits::toDisplay(m_valueMb, m_unit));
}
