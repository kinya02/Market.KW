#pragma once

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QString>

class Database
{
public:
    bool open(const QString& fileName)
    {
        QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
        db.setDatabaseName(fileName);

        if (!db.open())
        {
            qDebug() << "Klaida: duomenų bazė neatsidarė";
            return false;
        }

        QSqlQuery query;
        query.exec("PRAGMA foreign_keys = ON");

        qDebug() << "Duomenų bazė atidaryta";
        return true;
    }

    bool createTables()
    {
        QSqlQuery query;

        bool ok = query.exec(
            "CREATE TABLE IF NOT EXISTS users ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT, "
            "name TEXT NOT NULL, "
            "email TEXT NOT NULL UNIQUE, "
            "password TEXT NOT NULL, "
            "role TEXT NOT NULL CHECK (role IN ('admin', 'seller', 'customer')))"
        );
        if (!ok)
        {
            qDebug() << "Klaida (users):" << query.lastError().text();
            return false;
        }

        ok = query.exec(
            "CREATE TABLE IF NOT EXISTS items ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT, "
            "title TEXT NOT NULL, "
            "description TEXT, "
            "price REAL NOT NULL CHECK (price > 0), "
            "type TEXT NOT NULL CHECK (type IN ('clothing', 'electronics', 'book')), "
            "status TEXT NOT NULL DEFAULT 'available' CHECK (status IN ('available', 'sold')), "
            "seller_id INTEGER NOT NULL, "
            "FOREIGN KEY (seller_id) REFERENCES users(id))"
        );
        if (!ok)
        {
            qDebug() << "Klaida (items):" << query.lastError().text();
            return false;
        }

        ok = query.exec(
            "CREATE TABLE IF NOT EXISTS purchases ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT, "
            "item_id INTEGER NOT NULL UNIQUE, "
            "buyer_id INTEGER NOT NULL, "
            "purchase_date TEXT NOT NULL, "
            "price REAL NOT NULL CHECK (price > 0), "
            "FOREIGN KEY (item_id) REFERENCES items(id), "
            "FOREIGN KEY (buyer_id) REFERENCES users(id))"
        );
        if (!ok)
        {
            qDebug() << "Klaida (purchases):" << query.lastError().text();
            return false;
        }

        ok = query.exec(
            "CREATE TABLE IF NOT EXISTS favorites ("
            "customer_id INTEGER NOT NULL, "
            "item_id INTEGER NOT NULL, "
            "PRIMARY KEY (customer_id, item_id), "
            "FOREIGN KEY (customer_id) REFERENCES users(id), "
            "FOREIGN KEY (item_id) REFERENCES items(id))"
        );
        if (!ok)
        {
            qDebug() << "Klaida (favorites):" << query.lastError().text();
            return false;
        }

        qDebug() << "Visos lentelės paruoštos";
        return true;
    }

    bool hasUsers()
    {
        QSqlQuery query("SELECT COUNT(*) FROM users");
        return query.next() && query.value(0).toInt() > 0;
    }

    bool hasItems()
    {
        QSqlQuery query("SELECT COUNT(*) FROM items");
        return query.next() && query.value(0).toInt() > 0;
    }
};