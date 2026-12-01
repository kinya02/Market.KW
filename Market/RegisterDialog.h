#pragma once

#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QFormLayout>
#include <QMessageBox>
#include <QSet>
#include <vector>
#include <utility>
#include "IUserRepository.h"

class RegisterDialog : public QDialog
{
public:
    static std::vector<std::pair<QString, QString>> freeRoles(IUserRepository& repository)
    {
        QSet<QString> taken;
        for (const auto& user : repository.allUsers())
            taken.insert(user->role());

        std::vector<std::pair<QString, QString>> free;
        const std::pair<QString, QString> all[] = {
            {"Administratorius", "admin"},
            {"Pardavėjas", "seller"},
            {"Pirkėjas", "customer"}
        };

        for (const auto& role : all)
        {
            if (!taken.contains(role.second))
                free.push_back(role);
        }
        return free;
    }

    RegisterDialog(IUserRepository& repository, QWidget* parent = nullptr)
        : QDialog(parent), m_repository(repository)
    {
        setWindowTitle("Registracija");

        m_nameEdit = new QLineEdit;
        m_emailEdit = new QLineEdit;

        m_passwordEdit = new QLineEdit;
        m_passwordEdit->setEchoMode(QLineEdit::Password);

        m_roleCombo = new QComboBox;
        for (const auto& role : freeRoles(repository))
            m_roleCombo->addItem(role.first, role.second);

        QPushButton* registerButton = new QPushButton("Registruotis");

        QFormLayout* layout = new QFormLayout(this);
        layout->addRow("Vardas", m_nameEdit);
        layout->addRow("El. paštas", m_emailEdit);
        layout->addRow("Slaptažodis", m_passwordEdit);
        layout->addRow("Rolė", m_roleCombo);
        layout->addRow(registerButton);

        connect(registerButton, &QPushButton::clicked, this, [this]() { tryRegister(); });
    }

private:
    void tryRegister()
    {
        QString name = m_nameEdit->text().trimmed();
        QString email = m_emailEdit->text().trimmed();
        QString password = m_passwordEdit->text();

        if (name.isEmpty() || !email.contains("@") || password.length() < 6)
        {
            QMessageBox::warning(this, "Registracija",
                "Įveskite vardą, teisingą el. paštą ir slaptažodį (bent 6 simboliai)");
            return;
        }

        if (m_repository.addUser(name, email, password, m_roleCombo->currentData().toString()))
        {
            QMessageBox::information(this, "Registracija", "Registracija sėkminga");
            accept();
        }
        else
        {
            QMessageBox::warning(this, "Registracija", "Toks el. paštas jau naudojamas");
        }
    }

    IUserRepository& m_repository;
    QLineEdit* m_nameEdit;
    QLineEdit* m_emailEdit;
    QLineEdit* m_passwordEdit;
    QComboBox* m_roleCombo;
};