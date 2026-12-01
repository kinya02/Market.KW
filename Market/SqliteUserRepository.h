#pragma once

#include <QSqlQuery>
#include <QSqlError>
#include <QSqlDatabase>
#include <QCryptographicHash>
#include <QDebug>
#include "IUserRepository.h"
#include "Administrator.h"
#include "Seller.h"
#include "Customer.h"

class SqliteUserRepository : public IUserRepository
{
public:
    bool addUser(const QString& name, const QString& email,
        const QString& password, const QString& role) override
    {
        QSqlQuery query;
        query.prepare("INSERT INTO users (name, email, password, role) "
            "VALUES (:name, :email, :password, :role)");
        query.bindValue(":name", name);
        query.bindValue(":email", email);
        query.bindValue(":password", hashPassword(password));
        query.bindValue(":role", role);

        if (!query.exec())
        {
            qDebug() << "Klaida (addUser):" << query.lastError().text();
            return false;
        }
        return true;
    }

    std::unique_ptr<UserAccount> login(const QString& email,
        const QString& password) override
    {
        QSqlQuery query;
        query.prepare("SELECT id, name, email, role FROM users "
            "WHERE email = :email AND password = :password");
        query.bindValue(":email", email);
        query.bindValue(":password", hashPassword(password));

        if (!query.exec() || !query.next())
            return nullptr;

        return createUser(query.value(0).toInt(),
            query.value(1).toString(),
            query.value(2).toString(),
            query.value(3).toString());
    }

    std::vector<std::unique_ptr<UserAccount>> allUsers() override
    {
        std::vector<std::unique_ptr<UserAccount>> users;

        QSqlQuery query("SELECT id, name, email, role FROM users");
        while (query.next())
        {
            users.push_back(createUser(query.value(0).toInt(),
                query.value(1).toString(),
                query.value(2).toString(),
                query.value(3).toString()));
        }
        return users;
    }

    bool removeUser(int id) override
    {
        QSqlDatabase::database().transaction();

        QSqlQuery query;

        bool ok = deleteWhere(query,
            "DELETE FROM favorites WHERE customer_id = ? "
            "OR item_id IN (SELECT id FROM items WHERE seller_id = ?)", id, 2)
            && deleteWhere(query,
                "DELETE FROM purchases WHERE buyer_id = ? "
                "OR item_id IN (SELECT id FROM items WHERE seller_id = ?)", id, 2)
            && deleteWhere(query, "DELETE FROM items WHERE seller_id = ?", id, 1)
            && deleteWhere(query, "DELETE FROM users WHERE id = ?", id, 1);

        if (!ok)
        {
            qDebug() << "Klaida (removeUser):" << query.lastError().text();
            QSqlDatabase::database().rollback();
            return false;
        }

        QSqlDatabase::database().commit();
        return true;
    }

private:
    static bool deleteWhere(QSqlQuery& query, const QString& sql, int id, int count)
    {
        query.prepare(sql);
        for (int i = 0; i < count; ++i)
            query.addBindValue(id);
        return query.exec();
    }

    static std::unique_ptr<UserAccount> createUser(int id, const QString& name,
        const QString& email, const QString& role)
    {
        if (role == "admin")
            return std::make_unique<Administrator>(id, name, email);
        if (role == "seller")
            return std::make_unique<Seller>(id, name, email);
        return std::make_unique<Customer>(id, name, email);
    }

    static QString hashPassword(const QString& password)
    {
        QByteArray hash = QCryptographicHash::hash(password.toUtf8(),
            QCryptographicHash::Sha256);
        return QString(hash.toHex());
    }
};