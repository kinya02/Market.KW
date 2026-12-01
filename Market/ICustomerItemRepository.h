#pragma once

#include <memory>
#include <vector>
#include <QString>
#include "Item.h"

class ICustomerItemRepository
{
public:
    virtual ~ICustomerItemRepository() = default;

    virtual std::vector<std::unique_ptr<Item>> availableItems() = 0;

    virtual bool buyItem(int itemId, int buyerId) = 0;

    virtual bool addFavorite(int customerId, int itemId) = 0;

    virtual bool removeFavorite(int customerId, int itemId) = 0;

    virtual std::vector<std::unique_ptr<Item>> favoriteItems(int customerId) = 0;

    virtual QString descriptionOf(int itemId) = 0;
};