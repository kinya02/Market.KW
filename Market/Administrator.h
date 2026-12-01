#pragma once

#include "UserAccount.h"

class Administrator : public UserAccount
{
public:
    Administrator(int id, const QString& name, const QString& email)
        : UserAccount(id, name, email)
    {
    }

    QString role() const override { return "admin"; }
    bool canSell() const override { return false; }
    bool canBuy() const override { return false; }
    bool canManageUsers() const override { return true; }
};