#include "LoginWizardPage.h"
#include "minecraft/auth/AccountList.h"
#include "ui/dialogs/ChooseOfflineNameDialog.h"
#include "ui/dialogs/MSALoginDialog.h"
#include "ui_LoginWizardPage.h"

#include <QPushButton>
#include <QVBoxLayout>

#include "Application.h"
#include "fdz/FdzAccountButtons.h"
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
    // FDZ Launcher: ya no hace falta una cuenta Microsoft; sirve cualquiera de las tres.
    ui->label->setText(QString("<span style=\"font-size:14pt; font-weight:600;\">%1</span>").arg(tr("Añadir una cuenta")));
    ui->label_2->setText(tr("Para jugar a Minecraft necesitas al menos una cuenta. ¿Quieres añadir una ahora?"));
    ui->pushButton->setText(FdzAccountButtons::microsoftName());

    const auto fdz = FdzAccountButtons::fdzAccount(FdzAccountButtons::draslUrl());
    m_fdzButton->setText(fdz.text);
    m_fdzButton->setEnabled(fdz.enabled);

    m_offlineButton->setText(FdzAccountButtons::offlineName());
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
    const QString drasl = FdzAccountButtons::draslUrl();
    if (!FdzAccountButtons::fdzAccount(drasl).enabled)
        return;  // el botón ya está deshabilitado

    wizard()->hide();
    auto account = FdzAccountLoginDialog::newAccount(nullptr, drasl);
    wizard()->show();
    if (account) {
        accountAdded(account);
    }
}

void LoginWizardPage::addOfflineAccount()
{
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
