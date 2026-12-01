#pragma once

#include <vector>
#include <QStringList>

class IReportRepository
{
public:
    virtual ~IReportRepository() = default;

    virtual std::vector<QStringList> itemsReport() = 0;

    virtual std::vector<QStringList> purchasesReport() = 0;

    virtual std::vector<QStringList> favoritesReport() = 0;

    virtual std::vector<QStringList> purchasesOfCustomer(int customerId) = 0;
};