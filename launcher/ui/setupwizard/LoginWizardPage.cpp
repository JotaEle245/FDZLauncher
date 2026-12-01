#include "LoginWizardPage.h"
#include "minecraft/auth/AccountList.h"
#include "ui/dialogs/ChooseOfflineNameDialog.h"
#include "ui/dialogs/MSALoginDialog.h"
#include "ui_LoginWizardPage.h"

#include <QPushButton>
#include <QVBoxLayout>

#include "Application.h"
#include "fdz/FdzAccountButtons.h"
#include "fdz/FdzLauncherConfig.h"
#include "fdz/ui/FdzAccountLoginDialog.h"

LoginWizardPage::LoginWizardPage(QWidget* parent) : BaseWizardPage(parent), ui(new Ui::LoginWizardPage)
{
    ui->setupUi(this);

    // FDZ Launcher: los mismos tres botones que en "Administrar cuentas", debajo de "Cuenta Microsoft".
    m_fdzButton = new QPushButton(this);
    m_offlineButton = new QPushButton(this);
    const int index = ui->verticalLayout->indexOf(ui->pushButton);
    ui->verticalLayout->insertWidget(index + 1, m_fdzButton);
    ui->verticalLayout->insertWidget(index + 2, m_offlineButton);
    connect(m_fdzButton, &QPushButton::clicked, this, &LoginWizardPage::addFdzAccount);
    connect(m_offlineButton, &QPushButton::clicked, this, &LoginWizardPage::addOfflineAccount);
    if (auto* config = FdzLauncherConfigLoader::instance())
        connect(config, &FdzLauncherConfigLoader::changed, this, &LoginWizardPage::updateButtonStates);
    connect(APPLICATION->accounts(), &AccountList::listChanged, this, &LoginWizardPage::updateButtonStates);

    updateButtonStates();
}

LoginWizardPage::~LoginWizardPage()
{
    delete ui;
}

void LoginWizardPage::initializePage()
{
    updateButtonStates();
}

bool LoginWizardPage::validatePage()
{
    return true;
}

void LoginWizardPage::retranslate()
{
    ui->retranslateUi(this);
    updateButtonStates();
}

void LoginWizardPage::updateButtonStates()
{
    const FdzLauncherConfig config = FdzLauncherConfigLoader::current();
    const bool hasMinecraftAccount = APPLICATION->accounts()->anyAccountIsValid();

    ui->pushButton->setText(FdzAccountButtons::microsoftName());

    const auto fdz = FdzAccountButtons::fdzAccount(config, hasMinecraftAccount);
    m_fdzButton->setText(fdz.text);
    m_fdzButton->setEnabled(fdz.enabled);

    // Aquí, a diferencia de "Administrar cuentas", el botón se deshabilita mientras no haya una cuenta Microsoft con Minecraft.
    const auto offline = FdzAccountButtons::offline(config, hasMinecraftAccount, true);
    m_offlineButton->setText(offline.text);
    m_offlineButton->setEnabled(offline.enabled);
    m_offlineButton->setVisible(offline.visible);
}

void LoginWizardPage::accountAdded(const MinecraftAccountPtr& account)
{
    APPLICATION->accounts()->addAccount(account);
    APPLICATION->accounts()->setDefaultAccount(account);
    if (wizard()->currentId() == wizard()->pageIds().last()) {
        wizard()->accept();
    } else {
        wizard()->next();
    }
}

void LoginWizardPage::on_pushButton_clicked()
{
    wizard()->hide();
    auto account = MSALoginDialog::newAccount(nullptr);
    wizard()->show();
    if (account) {
        accountAdded(account);
    }
}

void LoginWizardPage::addFdzAccount()
{
    // El botón ya está deshabilitado en estos casos; se vuelve a comprobar por si cambió algo mientras tanto.
    const FdzLauncherConfig config = FdzLauncherConfigLoader::current();
    if (!FdzAccountButtons::fdzAccount(config, APPLICATION->accounts()->anyAccountIsValid()).enabled) {
        updateButtonStates();
        return;
    }

    wizard()->hide();
    auto account = FdzAccountLoginDialog::newAccount(nullptr, config.drasl);
    wizard()->show();
    if (account) {
        accountAdded(account);
    }
}

void LoginWizardPage::addOfflineAccount()
{
    if (!FdzAccountButtons::offline(FdzLauncherConfigLoader::current(), APPLICATION->accounts()->anyAccountIsValid(), true).enabled) {
        updateButtonStates();
        return;
    }

    // Mismo flujo que AccountListPage::on_actionAddOffline_triggered.
    ChooseOfflineNameDialog dialog(tr("Please enter your desired username to add your offline account."), this);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }
    if (const MinecraftAccountPtr account = MinecraftAccount::createOffline(dialog.getUsername())) {
        account->login()->start();  // The task will complete here.
        accountAdded(account);
    }
}
