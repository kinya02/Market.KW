#pragma once

#include <stdexcept>
#include <QString>

class Item
{
public:
    Item(int id, const QString& title, double price, int sellerId)
        : m_id(id), m_title(title), m_price(price), m_sellerId(sellerId)
    {
        if (price <= 0)
            throw std::invalid_argument("Kaina turi būti didesnė už nulį");
    }

    virtual ~Item() = default;

    int id() const { return m_id; }
    QString title() const { return m_title; }
    double price() const { return m_price; }
    int sellerId() const { return m_sellerId; }

    bool setPrice(double price)
    {
        if (price <= 0)
            return false;

        m_price = price;
        return true;
    }

    virtual double fee() const = 0;
    virtual QString type() const = 0;

private:
    int m_id;
    QString m_title;
    double m_price;
    int m_sellerId;
};