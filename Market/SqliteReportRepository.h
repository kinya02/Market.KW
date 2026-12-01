#pragma once

#include <QSqlQuery>
#include "IReportRepository.h"

class SqliteReportRepository : public IReportRepository
{
public:
    std::vector<QStringList> itemsReport() override
    {
        QSqlQuery query;
        query.exec("SELECT users.name, items.title, items.type, "
            "printf('%.2f', items.price), items.status "
            "FROM items JOIN users ON items.seller_id = users.id");
        return readRows(query, 5);
    }

    std::vector<QStringList> purchasesReport() override
    {
        QSqlQuery query;
        query.exec("SELECT users.name, items.title, "
            "printf('%.2f', purchases.price), purchases.purchase_date "
            "FROM purchases "
            "JOIN items ON purchases.item_id = items.id "
            "JOIN users ON purchases.buyer_id = users.id");
        return readRows(query, 4);
    }

    std::vector<QStringList> favoritesReport() override
    {
        QSqlQuery query;
        query.exec("SELECT users.name, items.title, printf('%.2f', items.price) "
            "FROM favorites "
            "JOIN items ON favorites.item_id = items.id "
            "JOIN users ON favorites.customer_id = users.id");
        return readRows(query, 3);
    }

    std::vector<QStringList> purchasesOfCustomer(int customerId) override
    {
        QSqlQuery query;
        query.prepare("SELECT items.title, items.type, "
            "printf('%.2f', purchases.price), purchases.purchase_date "
            "FROM purchases JOIN items ON purchases.item_id = items.id "
            "WHERE purchases.buyer_id = :customer_id");
        query.bindValue(":customer_id", customerId);
        query.exec();
        return readRows(query, 4);
    }

private:
    static std::vector<QStringList> readRows(QSqlQuery& query, int columns)
    {
        std::vector<QStringList> rows;

        while (query.next())
        {
            QStringList row;
            for (int i = 0; i < columns; ++i)
                row << query.value(i).toString();
            rows.push_back(row);
        }
        return rows;
    }
};