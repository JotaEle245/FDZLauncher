// SPDX-License-Identifier: GPL-3.0-only

#include <QApplication>
#include <QDoubleSpinBox>
#include <QSignalSpy>
#include <QTest>

#include "fdz/ui/FdzMemoryInput.h"

using namespace FdzMemoryUnits;

class FdzMemoryInputTest : public QObject {
    Q_OBJECT
   private slots:
    void initTestCase() { QLocale::setDefault(QLocale::c()); }

    void conversion()
    {
        QCOMPARE(toDisplay(1024, Unit::GB), 1.0);
        QCOMPARE(toDisplay(1536, Unit::GB), 1.5);
        QCOMPARE(fromDisplay(0.5, Unit::GB), 512);
        QCOMPARE(fromDisplay(1.2, Unit::GB), 1229);
        QCOMPARE(fromDisplay(700, Unit::MB), 700);
    }

    void format_()
    {
        QCOMPARE(format(6144), QString("6 GB"));
        QCOMPARE(format(1536), QString("1.5 GB"));
        QCOMPARE(format(700), QString("700 MB"));
    }

    void unitSwitchKeepsValue()
    {
        FdzMemoryInput input;
        input.setRange(8, 1048576);
        input.setValue(700);
        input.setUnit(Unit::GB);
        input.setUnit(Unit::MB);
        QCOMPARE(input.value(), 700);
    }

    void gbDisplayIsExact()
    {
        FdzMemoryInput input;
        input.setRange(8, 1048576);
        input.setUnit(Unit::GB);
        for (int mb : { 700, 1000, 1537, 6144 }) {
            input.setValue(mb);
            auto* spin = input.findChild<QDoubleSpinBox*>();
            QCOMPARE(qRound(spin->value() * 1024), mb);
            // Reescribir el valor mostrado no debe alterar los MB.
            spin->setValue(spin->value());
            QCOMPARE(input.value(), mb);
        }
    }

    void userEditInGb()
    {
        FdzMemoryInput input;
        input.setRange(8, 1048576);
        input.setValue(1024);
        input.setUnit(Unit::GB);
        QSignalSpy spy(&input, &FdzMemoryInput::valueChanged);
        input.findChild<QDoubleSpinBox*>()->setValue(2.0);
        QCOMPARE(input.value(), 2048);
        QCOMPARE(spy.count(), 1);
        QCOMPARE(spy.first().first().toInt(), 2048);
    }

    void clampsToRange()
    {
        FdzMemoryInput input;
        input.setRange(512, 4096);
        input.setValue(8192);
        QCOMPARE(input.value(), 4096);
    }

    void unitChangedSignal()
    {
        FdzMemoryInput input;
        QSignalSpy spy(&input, &FdzMemoryInput::unitChanged);
        input.setUnit(Unit::MB);
        QCOMPARE(spy.count(), 1);
        input.setUnit(Unit::MB);
        QCOMPARE(spy.count(), 1);
    }
};

QTEST_MAIN(FdzMemoryInputTest)

#include "FdzMemoryInput_test.moc"
