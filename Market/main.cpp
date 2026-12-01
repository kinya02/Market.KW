#include "Database.h"
#include "SqliteUserRepository.h"
#include "SqliteItemRepository.h"
#include "SqliteReportRepository.h"
#include "LoginDialog.h"
#include "AdminWindow.h"
#include "SellerWindow.h"
#include "CustomerWindow.h"
#include <QtWidgets/QApplication>
#include <QEventLoop>
#include <memory>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    app.setQuitOnLastWindowClosed(false);

    Database database;
    if (!database.open("market2.db"))
        return 1;
    database.createTables();

    SqliteUserRepository userRepository;
    SqliteItemRepository itemRepository;
    SqliteReportRepository reportRepository;

    if (!database.hasUsers())
    {
        userRepository.addUser("Administrator", "admin@market.lt", "admin123", "admin");
        userRepository.addUser("Seller", "seller@market.lt", "seller123", "seller");
        userRepository.addUser("Customer", "customer@market.lt", "customer123", "customer");
    }

    if (!database.hasItems())
    {
        for (const auto& account : userRepository.allUsers())
        {
            if (account->role() != "seller")
                continue;

            int sellerId = account->id();
            itemRepository.addItem("Žieminė striukė", "Šilta, dydis M", 35.00, "clothing", sellerId);
            itemRepository.addItem("Džinsai", "Mėlyni, dydis L", 20.00, "clothing", sellerId);
            itemRepository.addItem("Suknelė", "Vasarinė, dydis S", 25.00, "clothing", sellerId);
            itemRepository.addItem("Ausinės", "Belaidės", 15.00, "electronics", sellerId);
            itemRepository.addItem("Telefonas", "Naudotas, veikia gerai", 120.00, "electronics", sellerId);
            itemRepository.addItem("Planšetė", "10 colių ekranas", 90.00, "electronics", sellerId);
            itemRepository.addItem("Kroviklis", "USB-C", 8.00, "electronics", sellerId);
            itemRepository.addItem("Detektyvas", "Kietais viršeliais", 6.00, "book", sellerId);
            itemRepository.addItem("Vadovėlis", "Programavimo pagrindai", 12.00, "book", sellerId);
            itemRepository.addItem("Romanas", "Lietuvių autorius", 8.00, "book", sellerId);
            break;
        }
    }

    while (true)
    {
        LoginDialog loginDialog(userRepository);
        if (loginDialog.exec() != QDialog::Accepted)
            break;

        std::unique_ptr<UserAccount> user = loginDialog.takeUser();

        QWidget* window = nullptr;
        if (user->canManageUsers())
            window = new AdminWindow(*user, userRepository, reportRepository);
        else if (user->canSell())
            window = new SellerWindow(*user, itemRepository);
        else if (user->canBuy())
            window = new CustomerWindow(*user, itemRepository, reportRepository);

        if (!window)
            continue;

        window->setAttribute(Qt::WA_DeleteOnClose);

        QEventLoop loop;
        QObject::connect(window, &QObject::destroyed, &loop, &QEventLoop::quit);
        window->show();
        loop.exec();
    }

    return 0;
}