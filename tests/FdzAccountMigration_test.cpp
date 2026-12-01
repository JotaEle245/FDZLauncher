// SPDX-License-Identifier: GPL-3.0-only
// FDZ Launcher: migración de la dirección de Drasl (fdz/FdzAccountMigration.h)

#include <QTest>

#include "fdz/FdzAccountMigration.h"
#include "minecraft/auth/AccountData.h"
#include "minecraft/auth/MinecraftAccount.h"

namespace {

// Cuenta authlib-injector como la deja GetAuthlibInjectorApiLocation para Drasl: `<dirección>/authlib-injector`.
MinecraftAccountPtr draslAccount(const QString& base)
{
    auto account = MinecraftAccount::createFromUsernameAuthlibInjector("jugador", base + "/authlib-injector");
    account->accountData()->authlibInjectorMetadata = "bWV0YQ==";
    return account;
}

}  // namespace

class FdzAccountMigrationTest : public QObject {
    Q_OBJECT
   private slots:
    void movesAccountOnPreviousAddress()
    {
        auto account = draslAccount("https://viejo.ejemplo.com");
        AccountData& data = *account->accountData();
        QVERIFY(FdzAccountMigration::migrate(data, "https://drasl.ejemplo.com/", { "https://viejo.ejemplo.com/" }));
        QCOMPARE(data.customAuthlibInjectorUrl, QString("https://drasl.ejemplo.com/authlib-injector"));
        QCOMPARE(data.customAuthServerUrl, QString("https://drasl.ejemplo.com/authlib-injector/authserver"));
        QCOMPARE(data.customAccountServerUrl, QString("https://drasl.ejemplo.com/authlib-injector/api"));
        QCOMPARE(data.customSessionServerUrl, QString("https://drasl.ejemplo.com/authlib-injector/sessionserver"));
        QCOMPARE(data.customServicesServerUrl, QString("https://drasl.ejemplo.com/authlib-injector/minecraftservices"));
        QVERIFY(data.authlibInjectorMetadata.isEmpty());  // se vuelven a pedir al servidor nuevo

        // Ya migrada, no vuelve a cambiar.
        QVERIFY(!FdzAccountMigration::migrate(data, "https://drasl.ejemplo.com/", { "https://viejo.ejemplo.com/" }));
    }

    void keepsOtherServers()
    {
        // Otro servidor, uno cuyo nombre solo empieza igual y la dirección actual: no se tocan.
        for (const QString& base : { QString("https://ely.by/api"), QString("https://viejo.ejemplo.com.ar"),
                                     QString("https://drasl.ejemplo.com") }) {
            auto account = draslAccount(base);
            AccountData& data = *account->accountData();
            QVERIFY(!FdzAccountMigration::migrate(data, "https://drasl.ejemplo.com", { "https://viejo.ejemplo.com" }));
            QCOMPARE(data.customAuthlibInjectorUrl, base + "/authlib-injector");
            QCOMPARE(data.authlibInjectorMetadata, QString("bWV0YQ=="));
        }
    }

    void keepsOtherAccountTypes()
    {
        auto offline = MinecraftAccount::createOffline("jugador");
        QVERIFY(!FdzAccountMigration::migrate(*offline->accountData(), "https://drasl.ejemplo.com", { "https://viejo.ejemplo.com" }));
        auto msa = MinecraftAccount::createBlankMSA();
        QVERIFY(!FdzAccountMigration::migrate(*msa->accountData(), "https://drasl.ejemplo.com", { "https://viejo.ejemplo.com" }));
    }

    void needsCurrentAddress()
    {
        // Sin dirección actual no hay a dónde mover la cuenta.
        auto account = draslAccount("https://viejo.ejemplo.com");
        QVERIFY(!FdzAccountMigration::migrate(*account->accountData(), "", { "https://viejo.ejemplo.com" }));
        QCOMPARE(account->accountData()->customAuthlibInjectorUrl, QString("https://viejo.ejemplo.com/authlib-injector"));
    }

    void handlesSeveralPreviousAddresses()
    {
        auto account = draslAccount("http://muy-viejo.ejemplo.com:25585");
        QVERIFY(FdzAccountMigration::migrate(*account->accountData(), "https://drasl.ejemplo.com",
                                             { "https://viejo.ejemplo.com", "HTTP://muy-viejo.ejemplo.com:25585/" }));
        QCOMPARE(account->accountData()->customAuthlibInjectorUrl, QString("https://drasl.ejemplo.com/authlib-injector"));
    }
};

QTEST_GUILESS_MAIN(FdzAccountMigrationTest)

#include "FdzAccountMigration_test.moc"
