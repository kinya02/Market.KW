#pragma once

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDate>
#include <QDebug>
#include "Clothing.h"
#include "Electronics.h"
#include "Book.h"
#include "ISellerItemRepository.h"
#include "ICustomerItemRepository.h"

class SqliteItemRepository : public ISellerItemRepository, public ICustomerItemRepository
{
public:
    bool addItem(const QString& title, const QString& description,
        double price, const QString& type, int sellerId) override
    {
        QSqlQuery query;
        query.prepare("INSERT INTO items (title, description, price, type, seller_id) "
            "VALUES (:title, :description, :price, :type, :seller_id)");
        query.bindValue(":title", title);
        query.bindValue(":description", description);
        query.bindValue(":price", price);
        query.bindValue(":type", type);
        query.bindValue(":seller_id", sellerId);

        if (!query.exec())
        {
            qDebug() << "Klaida (addItem):" << query.lastError().text();
            return false;
        }
        return true;
    }

    bool updatePrice(int itemId, double price) override
    {
        if (price <= 0)
            return false;

        QSqlQuery query;
        query.prepare("UPDATE items SET price = :price "
            "WHERE id = :id AND status = 'available'");
        query.bindValue(":price", price);
        query.bindValue(":id", itemId);

        return query.exec() && query.numRowsAffected() > 0;
    }

    bool removeItem(int itemId) override
    {
        QSqlDatabase::database().transaction();

        QSqlQuery query;
        query.prepare("DELETE FROM favorites WHERE item_id = :id");
        query.bindValue(":id", itemId);
        bool ok = query.exec();

        if (ok)
        {
            query.prepare("DELETE FROM items WHERE id = :id AND status = 'available'");
            query.bindValue(":id", itemId);
            ok = query.exec();
        }

        if (!ok)
        {
            qDebug() << "Klaida (removeItem):" << query.lastError().text();
            QSqlDatabase::database().rollback();
            return false;
        }

        QSqlDatabase::database().commit();
        return true;
    }

    std::vector<std::unique_ptr<Item>> availableItems() override
    {
        QSqlQuery query;
        query.prepare("SELECT id, title, price, type, seller_id FROM items "
            "WHERE status = 'available'");
        query.exec();
        return readItems(query);
    }

    std::vector<std::unique_ptr<Item>> itemsOfSeller(int sellerId) override
    {
        QSqlQuery query;
        query.prepare("SELECT id, title, price, type, seller_id FROM items "
            "WHERE seller_id = :seller_id AND status = 'available'");
        query.bindValue(":seller_id", sellerId);
        query.exec();
        return readItems(query);
    }

    bool buyItem(int itemId, int buyerId) override
    {
        QSqlQuery query;
        query.prepare("SELECT price FROM items WHERE id = :id AND status = 'available'");
        query.bindValue(":id", itemId);

        if (!query.exec() || !query.next())
            return false;

        double price = query.value(0).toDouble();

        QSqlDatabase::database().transaction();

        query.prepare("INSERT INTO purchases (item_id, buyer_id, purchase_date, price) "
            "VALUES (:item_id, :buyer_id, :date, :price)");
        query.bindValue(":item_id", itemId);
        query.bindValue(":buyer_id", buyerId);
        query.bindValue(":date", QDate::currentDate().toString(Qt::ISODate));
        query.bindValue(":price", price);
        bool ok = query.exec();

        if (ok)
        {
            query.prepare("UPDATE items SET status = 'sold' WHERE id = :id");
            query.bindValue(":id", itemId);
            ok = query.exec();
        }

        if (!ok)
        {
            qDebug() << "Klaida (buyItem):" << query.lastError().text();
            QSqlDatabase::database().rollback();
            return false;
        }

        QSqlDatabase::database().commit();
        return true;
    }

    bool addFavorite(int customerId, int itemId) override
    {
        QSqlQuery query;
        query.prepare("INSERT OR IGNORE INTO favorites (customer_id, item_id) "
            "VALUES (:customer_id, :item_id)");
        query.bindValue(":customer_id", customerId);
        query.bindValue(":item_id", itemId);
        return query.exec();
    }

    bool removeFavorite(int customerId, int itemId) override
    {
        QSqlQuery query;
        query.prepare("DELETE FROM favorites "
            "WHERE customer_id = :customer_id AND item_id = :item_id");
        query.bindValue(":customer_id", customerId);
        query.bindValue(":item_id", itemId);
        return query.exec();
    }

    std::vector<std::unique_ptr<Item>> favoriteItems(int customerId) override
    {
        QSqlQuery query;
        query.prepare("SELECT items.id, items.title, items.price, items.type, items.seller_id "
            "FROM items JOIN favorites ON items.id = favorites.item_id "
            "WHERE favorites.customer_id = :customer_id AND items.status = 'available'");
        query.bindValue(":customer_id", customerId);
        query.exec();
        return readItems(query);
    }

    QString descriptionOf(int itemId) override

    {
        QSqlQuery query;
        query.prepare("SELECT description FROM items WHERE id = :id");
        query.bindValue(":id", itemId);

        if (!query.exec() || !query.next())
            return QString();

        return query.value(0).toString();
    }

private:
    static std::unique_ptr<Item> createItem(int id, const QString& title, double price,
        const QString& type, int sellerId)
    {
        if (type == "clothing")
            return std::make_unique<Clothing>(id, title, price, sellerId);
        if (type == "electronics")
            return std::make_unique<Electronics>(id, title, price, sellerId);
        return std::make_unique<Book>(id, title, price, sellerId);
    }

    static std::vector<std::unique_ptr<Item>> readItems(QSqlQuery& query)
    {
        std::vector<std::unique_ptr<Item>> items;

        while (query.next())
        {
            items.push_back(createItem(query.value(0).toInt(),
                query.value(1).toString(),
                query.value(2).toDouble(),
                query.value(3).toString(),
                query.value(4).toInt()));
        }
        return items;
    }
};