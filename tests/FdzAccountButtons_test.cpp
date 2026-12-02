// SPDX-License-Identifier: GPL-3.0-only
// FDZ Launcher: estado de los botones de cuentas (fdz/FdzAccountButtons.h)

#include <QTest>

#include "fdz/FdzAccountButtons.h"
#include "minecraft/auth/AccountData.h"
#include "minecraft/auth/AccountList.h"
#include "minecraft/auth/MinecraftAccount.h"

namespace {

MinecraftAccountPtr msaAccount(bool ownsMinecraft)
{
    auto account = MinecraftAccount::createBlankMSA();
    account->accountData()->minecraftEntitlement.ownsMinecraft = ownsMinecraft;
    return account;
}

FdzLauncherConfig config(bool offlineAllowed, const QString& drasl = QString())
{
    FdzLauncherConfig result;
    result.drasl = drasl;
    result.offlineAllowed = offlineAllowed;
    return result;
}

}  // namespace

class FdzAccountButtonsTest : public QObject {
    Q_OBJECT
   private slots:
    void fdzAccountWithoutDrasl()
    {
        const auto state = FdzAccountButtons::fdzAccount(config(true));
        QVERIFY(!state.enabled);
        QVERIFY(state.text.contains("Próximamente"));
    }

    void fdzAccountWithDrasl()
    {
        const auto state = FdzAccountButtons::fdzAccount(config(true, "https://drasl.ejemplo.com"));
        QVERIFY(state.enabled);
        QCOMPARE(state.text, FdzAccountButtons::fdzName());
    }

    void offlineButton()
    {
        const auto allowed = FdzAccountButtons::offline(config(true));
        QVERIFY(allowed.enabled);
        QVERIFY(allowed.visible);
        QCOMPARE(allowed.text, FdzAccountButtons::offlineName());

        const auto denied = FdzAccountButtons::offline(config(false));
        QVERIFY(!denied.visible);
    }

    void emptyList()
    {
        AccountList accounts;
        QVERIFY(!FdzAccountButtons::hasPlayableAccount(&accounts, config(true)));
        QVERIFY(!FdzAccountButtons::hasPlayableAccount(&accounts, config(false)));
        QVERIFY(!FdzAccountButtons::hasAnyAccount(&accounts));
    }

    void microsoftAccountWithMinecraft()
    {
        AccountList accounts;
        accounts.addAccount(msaAccount(true));
        QVERIFY(FdzAccountButtons::hasPlayableAccount(&accounts, config(true)));
        QVERIFY(FdzAccountButtons::hasPlayableAccount(&accounts, config(false)));
        QVERIFY(FdzAccountButtons::hasAnyAccount(&accounts));
    }

    void microsoftAccountWithoutMinecraft()
    {
        AccountList accounts;
        accounts.addAccount(msaAccount(false));
        QVERIFY(!FdzAccountButtons::hasPlayableAccount(&accounts, config(true)));
        QVERIFY(!FdzAccountButtons::hasAnyAccount(&accounts));
    }

    void offlineAccount()
    {
        AccountList accounts;
        accounts.addAccount(MinecraftAccount::createOffline("jugador"));
        QVERIFY(FdzAccountButtons::hasPlayableAccount(&accounts, config(true)));
        QVERIFY(!FdzAccountButtons::hasPlayableAccount(&accounts, config(false)));
        // Aunque launcher.json las desactive, hasAnyAccount la cuenta (el asistente no vuelve a pedir una cuenta).
        QVERIFY(FdzAccountButtons::hasAnyAccount(&accounts));
    }

    void offlineAccountDoesNotHideMicrosoftOne()
    {
        AccountList accounts;
        accounts.addAccount(MinecraftAccount::createOffline("jugador"));
        accounts.addAccount(msaAccount(true));
        QVERIFY(FdzAccountButtons::hasPlayableAccount(&accounts, config(false)));
    }
};

QTEST_GUILESS_MAIN(FdzAccountButtonsTest)

#include "FdzAccountButtons_test.moc"
