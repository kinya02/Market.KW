#pragma once

#include <QWidget>
#include <QTabWidget>
#include <QTableWidget>
#include <QHeaderView>
#include <QPushButton>
#include <QVBoxLayout>
#include <QMessageBox>
#include "UserAccount.h"
#include "IUserRepository.h"
#include "IReportRepository.h"

class AdminWindow : public QWidget
{
public:
    AdminWindow(const UserAccount& admin, IUserRepository& users,
        IReportRepository& reports, QWidget* parent = nullptr)
        : QWidget(parent), m_admin(admin), m_users(users), m_reports(reports)
    {
        setWindowTitle("Market (administratorius) – " + admin.name());
        resize(800, 500);

        m_usersTable = createTable({ "ID", "Vardas", "El. paštas", "Rolė" });
        m_itemsTable = createTable({ "Pardavėjas", "Pavadinimas", "Tipas", "Kaina (€)", "Būsena" });
        m_purchasesTable = createTable({ "Pirkėjas", "Daiktas", "Kaina (€)", "Data" });
        m_favoritesTable = createTable({ "Pirkėjas", "Daiktas", "Kaina (€)" });

        QPushButton* removeButton = new QPushButton("Šalinti naudotoją");

        QWidget* usersTab = new QWidget;
        QVBoxLayout* usersLayout = new QVBoxLayout(usersTab);
        usersLayout->addWidget(m_usersTable);
        usersLayout->addWidget(removeButton);

        QTabWidget* tabs = new QTabWidget;
        tabs->addTab(usersTab, "Naudotojai");
        tabs->addTab(m_itemsTable, "Pardavėjų daiktai");
        tabs->addTab(m_purchasesTable, "Pirkiniai");
        tabs->addTab(m_favoritesTable, "Patikę daiktai");

        QPushButton* logoutButton = new QPushButton("Atsijungti");

        QVBoxLayout* layout = new QVBoxLayout(this);
        layout->addWidget(tabs);
        layout->addWidget(logoutButton);

        connect(removeButton, &QPushButton::clicked, this, [this]() { removeSelected(); });
        connect(logoutButton, &QPushButton::clicked, this, &QWidget::close);

        refresh();
    }

private:
    static QTableWidget* createTable(const QStringList& headers)
    {
        QTableWidget* table = new QTableWidget;
        table->setColumnCount(headers.size());
        table->setHorizontalHeaderLabels(headers);
        table->setSelectionBehavior(QAbstractItemView::SelectRows);
        table->setSelectionMode(QAbstractItemView::SingleSelection);
        table->setEditTriggers(QAbstractItemView::NoEditTriggers);
        table->horizontalHeader()->setStretchLastSection(true);
        return table;
    }

    static void fillRows(QTableWidget* table, const std::vector<QStringList>& rows)
    {
        table->setRowCount(static_cast<int>(rows.size()));

        for (int row = 0; row < static_cast<int>(rows.size()); ++row)
        {
            for (int column = 0; column < rows[row].size(); ++column)
                table->setItem(row, column, new QTableWidgetItem(rows[row][column]));
        }
    }

    void refresh()
    {
        auto users = m_users.allUsers();
        m_usersTable->setRowCount(static_cast<int>(users.size()));

        for (int row = 0; row < static_cast<int>(users.size()); ++row)
        {
            const UserAccount& user = *users[row];
            m_usersTable->setItem(row, 0, new QTableWidgetItem(QString::number(user.id())));
            m_usersTable->setItem(row, 1, new QTableWidgetItem(user.name()));
            m_usersTable->setItem(row, 2, new QTableWidgetItem(user.email()));
            m_usersTable->setItem(row, 3, new QTableWidgetItem(user.role()));
        }

        fillRows(m_itemsTable, m_reports.itemsReport());
        fillRows(m_purchasesTable, m_reports.purchasesReport());
        fillRows(m_favoritesTable, m_reports.favoritesReport());
    }

    void removeSelected()
    {
        int row = m_usersTable->currentRow();
        if (row < 0)
        {
            QMessageBox::information(this, "Market", "Pasirinkite naudotoją");
            return;
        }

        int userId = m_usersTable->item(row, 0)->text().toInt();

        if (userId == m_admin.id())
        {
            QMessageBox::warning(this, "Market", "Negalima pašalinti savęs");
            return;
        }

        auto answer = QMessageBox::question(this, "Market", "Ar tikrai šalinti naudotoją?");
        if (answer != QMessageBox::Yes)
            return;

        if (m_users.removeUser(userId))
            refresh();
        else
            QMessageBox::warning(this, "Market", "Nepavyko pašalinti");
    }

    const UserAccount& m_admin;
    IUserRepository& m_users;
    IReportRepository& m_reports;
    QTableWidget* m_usersTable;
    QTableWidget* m_itemsTable;
    QTableWidget* m_purchasesTable;
    QTableWidget* m_favoritesTable;
};