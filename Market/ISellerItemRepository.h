#pragma once

#include <memory>
#include <vector>
#include <QString>
#include "Item.h"

class ISellerItemRepository
{
public:
    virtual ~ISellerItemRepository() = default;

    virtual bool addItem(const QString& title, const QString& description,
        double price, const QString& type, int sellerId) = 0;

    virtual bool updatePrice(int itemId, double price) = 0;

    virtual bool removeItem(int itemId) = 0;

    virtual std::vector<std::unique_ptr<Item>> itemsOfSeller(int sellerId) = 0;
};