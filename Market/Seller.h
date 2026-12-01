#pragma once

#include "UserAccount.h"

class Seller : public UserAccount
{
public:
    Seller(int id, const QString& name, const QString& email)
        : UserAccount(id, name, email)
    {
    }

    QString role() const override { return "seller"; }
    bool canSell() const override { return true; }
    bool canBuy() const override { return false; }
    bool canManageUsers() const override { return false; }
};