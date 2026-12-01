#pragma once
#include "Item.h"

class Book : public Item
{
public:
    Book(int id, const QString& title, double price, int sellerId)
        : Item(id, title, price, sellerId)
    {
    }

    double fee() const override { return 0.50; }

    QString type() const override { return "book"; }
};