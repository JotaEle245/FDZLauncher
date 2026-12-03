// SPDX-License-Identifier: GPL-3.0-only
/*
 *  FDZ Launcher - inicio de sesión con la "Cuenta FDZ" (ver FdzAccountLoginDialog.h)
 */

#include "FdzAccountLoginDialog.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QUrl>
#include <QVBoxLayout>

#include "Application.h"
#include "net/NetJob.h"

namespace {

// Igual que AuthlibInjectorLoginDialog::fixUrl, para que la cuenta quede con la misma dirección que si se
// agregara con el botón genérico de authlib-injector.
QString fixUrl(const QString& url)
{
    QString fixed = url.trimmed();
    if (!fixed.contains("://"))
        fixed.prepend("https://");
    if (fixed.endsWith("/"))
        fixed.chop(1);
    return fixed;
}

}  // namespace

FdzAccountLoginDialog::FdzAccountLoginDialog(QWidget* parent, const QString& serverUrl) : QDialog(parent), m_serverUrl(fixUrl(serverUrl))
{
    setWindowTitle(tr("Cuenta Epoch"));
    setMinimumWidth(420);

    auto* layout = new QVBoxLayout(this);

    // El enlace es la página del servidor Drasl, donde se crea la cuenta.
    const QUrl site(m_serverUrl + "/");
    auto* message = new QLabel(tr("Inicia sesión con tu Cuenta Epoch. Si no tienes una, regístrate en %1.")
                                   .arg(QStringLiteral("<a href=\"%1\">%2</a>")
                                            .arg(site.toString().toHtmlEscaped(), site.host().toHtmlEscaped())),
                               this);
    message->setWordWrap(true);
    message->setTextFormat(Qt::RichText);
    message->setOpenExternalLinks(true);
    layout->addWidget(message);

    auto* form = new QFormLayout();
    m_user = new QLineEdit(this);
    m_pass = new QLineEdit(this);
    m_pass->setEchoMode(QLineEdit::Password);
    form->addRow(tr("Usuario:"), m_user);
    form->addRow(tr("Contraseña:"), m_pass);
    layout->addLayout(form);

    m_loading = new QLabel(tr("Iniciando sesión..."), this);
    m_loading->setVisible(false);
    layout->addWidget(m_loading);

    m_error = new QLabel(this);
    m_error->setWordWrap(true);
    m_error->setTextFormat(Qt::RichText);
    m_error->setVisible(false);
    layout->addWidget(m_error);

    m_buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    layout->addWidget(m_buttons);

    connect(m_buttons, &QDialogButtonBox::accepted, this, &FdzAccountLoginDialog::accept);
    connect(m_buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    connect(m_user, &QLineEdit::textEdited, this, &FdzAccountLoginDialog::updateOkButton);
    connect(m_pass, &QLineEdit::textEdited, this, &FdzAccountLoginDialog::updateOkButton);

    updateOkButton();
    m_user->setFocus();
}

void FdzAccountLoginDialog::updateOkButton()
{
    m_buttons->button(QDialogButtonBox::Ok)->setEnabled(!m_user->text().isEmpty() && !m_pass->text().isEmpty());
}

void FdzAccountLoginDialog::setUserInputsEnabled(bool enable)
{
    m_user->setEnabled(enable);
    m_pass->setEnabled(enable);
    m_buttons->setEnabled(enable);
}

// Paso 1: la dirección de la API (mismo flujo que AuthlibInjectorLoginDialog::accept).
void FdzAccountLoginDialog::accept()
{
    m_error->setVisible(false);
    setUserInputsEnabled(false);
    m_loading->setVisible(true);

    auto netJob = NetJob::Ptr(new NetJob("Get authlib-injector API root", APPLICATION->network()));
    netJob->setAskRetry(false);
    netJob->setAutoRetryLimit(0);

    m_apiLocationRequest = GetAuthlibInjectorApiLocation::make(m_serverUrl, m_account, m_user->text());
    netJob->addNetAction(m_apiLocationRequest);

    m_apiLocationTask.reset(netJob);
    connect(netJob.get(), &NetJob::succeeded, this, &FdzAccountLoginDialog::onApiLocationSucceeded);
    connect(netJob.get(), &NetJob::failed, this, &FdzAccountLoginDialog::onApiLocationFailed);
    m_apiLocationTask->start();
}

// Paso 2: iniciar sesión con la contraseña.
void FdzAccountLoginDialog::onApiLocationSucceeded()
{
    m_account = m_apiLocationRequest->getAccount();
    m_loginTask = m_account->login(false, m_pass->text());
    connect(m_loginTask.get(), &Task::failed, this, &FdzAccountLoginDialog::onTaskFailed);
    connect(m_loginTask.get(), &Task::succeeded, this, [this] { QDialog::accept(); });
    connect(m_loginTask.get(), &Task::status, this, [this](const QString& status) { m_loading->setText(status); });
    m_loginTask->start();
}

void FdzAccountLoginDialog::onApiLocationFailed()
{
    onTaskFailed(m_apiLocationRequest->errorString());
}

void FdzAccountLoginDialog::onTaskFailed(const QString& reason)
{
    QString processed;
    for (const auto& line : reason.split('\n')) {
        if (!line.isEmpty())
            processed += "<font color='red'>" + line.toHtmlEscaped() + "</font><br />";
        else
            processed += "<br />";
    }
    m_error->setText(processed);
    m_error->setVisible(true);

    setUserInputsEnabled(true);
    m_loading->setVisible(false);
    m_loading->setText(tr("Iniciando sesión..."));
}

MinecraftAccountPtr FdzAccountLoginDialog::newAccount(QWidget* parent, const QString& serverUrl)
{
    FdzAccountLoginDialog dlg(parent, serverUrl);
    if (dlg.exec() == QDialog::Accepted)
        return dlg.m_account;
    return nullptr;
}
