// SPDX-License-Identifier: GPL-3.0-only
// FDZ Launcher: lectura de la configuración remota del launcher (fdz/FdzLauncherConfig.h)

#include <QTest>

#include "fdz/FdzLauncherConfig.h"

class FdzLauncherConfigTest : public QObject {
    Q_OBJECT
   private slots:
    void defaultsWithoutFile()
    {
        // Sin archivo ni copia: Drasl vacío y cuentas sin conexión permitidas.
        const FdzLauncherConfig config;
        QVERIFY(config.drasl.isEmpty());
        QVERIFY(config.draslPrevious.isEmpty());
        QVERIFY(config.offlineAllowed);
        // Sin cargador iniciado, la configuración vigente es la de por defecto.
        QVERIFY(FdzLauncherConfigLoader::current() == FdzLauncherConfig());
    }

    void parsesFullFile()
    {
        const QByteArray json = R"({
            "formato": 1,
            "cuentas": {
              "drasl": " https://drasl.ejemplo.com/ ",
              "drasl-anteriores": ["https://viejo.ejemplo.com/", "http://otro.ejemplo.com"],
              "sin-conexion": false
            }
        })";
        FdzLauncherConfig config;
        QString error;
        QVERIFY(FdzLauncherConfig::parse(json, config, error));
        QCOMPARE(config.drasl, QString("https://drasl.ejemplo.com/"));
        QCOMPARE(config.draslPrevious, QStringList({ "https://viejo.ejemplo.com/", "http://otro.ejemplo.com" }));
        QVERIFY(!config.offlineAllowed);
    }

    void exampleFromDocs()
    {
        // El ejemplo vacío de la documentación equivale a los valores por defecto.
        const QByteArray json = R"({ "formato": 1, "cuentas": { "drasl": "", "drasl-anteriores": [], "sin-conexion": true } })";
        FdzLauncherConfig config;
        QString error;
        QVERIFY(FdzLauncherConfig::parse(json, config, error));
        QVERIFY(config == FdzLauncherConfig());
    }

    void missingFieldsUseDefaults()
    {
        FdzLauncherConfig config;
        config.drasl = "https://algo.ejemplo.com/";
        config.offlineAllowed = false;
        QString error;
        QVERIFY(FdzLauncherConfig::parse(R"({ "formato": 1 })", config, error));
        QVERIFY(config == FdzLauncherConfig());
    }

    void invalidAddressesAreIgnored()
    {
        const QByteArray json = R"({
            "formato": 1,
            "cuentas": {
              "drasl": "ftp://drasl.ejemplo.com/",
              "drasl-anteriores": ["no es una url", 5, "https://bueno.ejemplo.com/", "file:///C:/x"],
              "sin-conexion": "no"
            }
        })";
        FdzLauncherConfig config;
        QString error;
        QVERIFY(FdzLauncherConfig::parse(json, config, error));
        QVERIFY(config.drasl.isEmpty());
        QCOMPARE(config.draslPrevious, QStringList({ "https://bueno.ejemplo.com/" }));
        QVERIFY(config.offlineAllowed);  // un valor que no es booleano no desactiva nada
    }

    void rejectsBadFiles_data()
    {
        QTest::addColumn<QByteArray>("json");
        QTest::newRow("no es JSON") << QByteArray("<html>404</html>");
        QTest::newRow("no es un objeto") << QByteArray("[1, 2]");
        QTest::newRow("sin formato") << QByteArray(R"({ "cuentas": { "sin-conexion": false } })");
        QTest::newRow("formato nuevo") << QByteArray(R"({ "formato": 2, "cuentas": { "sin-conexion": false } })");
    }

    void rejectsBadFiles()
    {
        QFETCH(QByteArray, json);
        FdzLauncherConfig config;
        config.drasl = "https://se-conserva.ejemplo.com/";
        QString error;
        QVERIFY(!FdzLauncherConfig::parse(json, config, error));
        QVERIFY(!error.isEmpty());
        QCOMPARE(config.drasl, QString("https://se-conserva.ejemplo.com/"));  // si falla, no se toca
    }
};

QTEST_GUILESS_MAIN(FdzLauncherConfigTest)

#include "FdzLauncherConfig_test.moc"
