#pragma once
#include <QWidget>
#include "BaseWizardPage.h"
#include "minecraft/auth/MinecraftAccount.h"

class QPushButton;

namespace Ui {
class LoginWizardPage;
}

class LoginWizardPage : public BaseWizardPage {
    Q_OBJECT

   public:
    explicit LoginWizardPage(QWidget* parent = nullptr);
    ~LoginWizardPage();

    void initializePage() override;
    bool validatePage() override;
    void retranslate() override;
   private slots:
    void on_pushButton_clicked();

   private:
    // FDZ Launcher: botones "Cuenta FDZ" y "Sin conexión" junto a "Cuenta Microsoft"
    void updateButtonStates();
    void addFdzAccount();
    void addOfflineAccount();
    void accountAdded(const MinecraftAccountPtr& account);

    Ui::LoginWizardPage* ui;
    QPushButton* m_fdzButton = nullptr;
    QPushButton* m_offlineButton = nullptr;
};
