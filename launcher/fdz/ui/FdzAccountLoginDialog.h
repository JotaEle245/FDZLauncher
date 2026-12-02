// SPDX-License-Identifier: GPL-3.0-only
/*
 *  FDZ Launcher - inicio de sesión con la "Cuenta FDZ"
 *
 *  La Cuenta FDZ es una cuenta authlib-injector en el servidor Drasl de FDZ. Esta ventana se basa en
 *  AuthlibInjectorLoginDialog de Fjord y usa el mismo flujo para crear la cuenta (GetAuthlibInjectorApiLocation
 *  y después MinecraftAccount::login), pero solo pide usuario y contraseña: la dirección del servidor sale de
 *  la compilación (BuildConfig.FDZ_DRASL_URL) y no se muestra ni se edita.
 */

#pragma once

#include <QDialog>

#include "GetAuthlibInjectorApiLocation.h"
#include "minecraft/auth/MinecraftAccount.h"
#include "tasks/Task.h"

class QDialogButtonBox;
class QLabel;
class QLineEdit;

class FdzAccountLoginDialog : public QDialog {
    Q_OBJECT
   public:
    /** Pide usuario y contraseña de la Cuenta FDZ en `serverUrl`. Devuelve la cuenta creada, o nullptr si se cancela. */
    static MinecraftAccountPtr newAccount(QWidget* parent, const QString& serverUrl);

   protected:
    void accept() override;

   private:
    FdzAccountLoginDialog(QWidget* parent, const QString& serverUrl);

    void setUserInputsEnabled(bool enable);
    void updateOkButton();
    void onApiLocationFailed();
    void onApiLocationSucceeded();
    void onTaskFailed(const QString& reason);

    QString m_serverUrl;
    QLineEdit* m_user = nullptr;
    QLineEdit* m_pass = nullptr;
    QLabel* m_loading = nullptr;
    QLabel* m_error = nullptr;
    QDialogButtonBox* m_buttons = nullptr;

    MinecraftAccountPtr m_account;
    Task::Ptr m_loginTask;
    Task::Ptr m_apiLocationTask;
    GetAuthlibInjectorApiLocation::Ptr m_apiLocationRequest;
};
