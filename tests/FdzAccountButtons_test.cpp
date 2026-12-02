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

}  // namespace

class FdzAccountButtonsTest : public QObject {
    Q_OBJECT
   private slots:
    void fdzAccountWithoutDrasl()
    {
        const auto state = FdzAccountButtons::fdzAccount(QString());
        QVERIFY(!state.enabled);
        QVERIFY(state.text.contains("Próximamente"));
    }

    void fdzAccountWithDrasl()
    {
        const auto state = FdzAccountButtons::fdzAccount("https://drasl.ejemplo.com");
        QVERIFY(state.enabled);
        QCOMPARE(state.text, FdzAccountButtons::fdzName());
    }

    void emptyList()
    {
        AccountList accounts;
        QVERIFY(!FdzAccountButtons::hasPlayableAccount(&accounts));
    }

    void microsoftAccountWithMinecraft()
    {
        AccountList accounts;
        accounts.addAccount(msaAccount(true));
        QVERIFY(FdzAccountButtons::hasPlayableAccount(&accounts));
    }

    void microsoftAccountWithoutMinecraft()
    {
        AccountList accounts;
        accounts.addAccount(msaAccount(false));
        QVERIFY(!FdzAccountButtons::hasPlayableAccount(&accounts));
    }

    void offlineAccount()
    {
        AccountList accounts;
        accounts.addAccount(MinecraftAccount::createOffline("jugador"));
        QVERIFY(FdzAccountButtons::hasPlayableAccount(&accounts));
    }

    void offlineAndMicrosoftAccounts()
    {
        AccountList accounts;
        accounts.addAccount(MinecraftAccount::createOffline("jugador"));
        accounts.addAccount(msaAccount(false));
        QVERIFY(FdzAccountButtons::hasPlayableAccount(&accounts));
    }
};

QTEST_GUILESS_MAIN(FdzAccountButtonsTest)

#include "FdzAccountButtons_test.moc"
