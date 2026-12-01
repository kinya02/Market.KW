#pragma once

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QMessageBox>
#include <memory>
#include "IUserRepository.h"
#include "RegisterDialog.h"

class LoginDialog : public QDialog
{
public:
    LoginDialog(IUserRepository& repository, QWidget* parent = nullptr)
        : QDialog(parent), m_repository(repository)
    {
        setWindowTitle("Prisijungimas");

        m_emailEdit = new QLineEdit;
        m_emailEdit->setPlaceholderText("El. paštas");

        m_passwordEdit = new QLineEdit;
        m_passwordEdit->setPlaceholderText("Slaptažodis");
        m_passwordEdit->setEchoMode(QLineEdit::Password);

        m_errorLabel = new QLabel;
        m_errorLabel->setStyleSheet("color: red");

        QPushButton* loginButton = new QPushButton("Prisijungti");
        QPushButton* registerButton = new QPushButton("Registruotis");

        QVBoxLayout* layout = new QVBoxLayout(this);
        layout->addWidget(m_emailEdit);
        layout->addWidget(m_passwordEdit);
        layout->addWidget(m_errorLabel);
        layout->addWidget(loginButton);
        layout->addWidget(registerButton);

        connect(loginButton, &QPushButton::clicked, this, [this]() { tryLogin(); });
        connect(registerButton, &QPushButton::clicked, this, [this]() { openRegistration(); });
    }

    std::unique_ptr<UserAccount> takeUser() { return std::move(m_user); }

private:
    void tryLogin()
    {
        m_user = m_repository.login(m_emailEdit->text(), m_passwordEdit->text());

        if (m_user)
            accept();
        else
            m_errorLabel->setText("Neteisingas el. paštas arba slaptažodis");
    }

    void openRegistration()
    {
        if (RegisterDialog::freeRoles(m_repository).empty())
        {
            QMessageBox::information(this, "Registracija",
                "Laisvų vietų nėra. Administratorius turi pašalinti naudotoją.");
            return;
        }

        RegisterDialog dialog(m_repository, this);
        dialog.exec();
    }

    IUserRepository& m_repository;
    QLineEdit* m_emailEdit;
    QLineEdit* m_passwordEdit;
    QLabel* m_errorLabel;
    std::unique_ptr<UserAccount> m_user;
};