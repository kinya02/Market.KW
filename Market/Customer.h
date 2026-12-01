#pragma once

#include "UserAccount.h"

class Customer : public UserAccount
{
public:
    Customer(int id, const QString& name, const QString& email)
        : UserAccount(id, name, email)
    {
    }

    QString role() const override { return "customer"; }
    bool canSell() const override { return false; }
    bool canBuy() const override { return true; }
    bool canManageUsers() const override { return false; }
};