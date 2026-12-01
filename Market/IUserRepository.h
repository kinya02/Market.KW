#pragma once

#include <memory>
#include <vector>
#include <QString>
#include "UserAccount.h"

class IUserRepository
{
public:
    virtual ~IUserRepository() = default;

    virtual bool addUser(const QString& name, const QString& email,
        const QString& password, const QString& role) = 0;

    virtual std::unique_ptr<UserAccount> login(const QString& email,
        const QString& password) = 0;

    virtual std::vector<std::unique_ptr<UserAccount>> allUsers() = 0;

    virtual bool removeUser(int id) = 0;
};