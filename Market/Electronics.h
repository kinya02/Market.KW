#pragma once
#include "Item.h"

class Electronics : public Item
{
public:
    Electronics(int id, const QString& title, double price, int sellerId)
        : Item(id, title, price, sellerId)
    {
    }

    double fee() const override { return price() * 0.10 + 1.0; }

    QString type() const override { return "electronics"; }
};