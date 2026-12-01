#pragma once
#include "Item.h"

class Clothing : public Item
{
public:
    Clothing(int id, const QString& title, double price, int sellerId)
        : Item(id, title, price, sellerId)
    {}

    double fee() const override { return price() * 0.05; }

    QString type() const override { return "clothing"; }
};