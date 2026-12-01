#pragma once

#include <QString>

class UserAccount
{
public:
    UserAccount(int id, const QString& name, const QString& email)
        : m_id(id), m_name(name), m_email(email)
    {
    }

    virtual ~UserAccount() = default;

    int id() const { return m_id; }
    QString name() const { return m_name; }
    QString email() const { return m_email; }

    virtual QString role() const = 0;
    virtual bool canSell() const = 0;
    virtual bool canBuy() const = 0;
    virtual bool canManageUsers() const = 0;

private:
    int m_id;
    QString m_name;
    QString m_email;
};