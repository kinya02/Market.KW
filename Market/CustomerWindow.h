#pragma once

#include <QWidget>
#include <QTabWidget>
#include <QTableWidget>
#include <QHeaderView>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <memory>
#include <vector>
#include "UserAccount.h"
#include "ICustomerItemRepository.h"
#include "IReportRepository.h"

class CustomerWindow : public QWidget
{
public:
    CustomerWindow(const UserAccount& customer, ICustomerItemRepository& items,
        IReportRepository& reports, QWidget* parent = nullptr)
        : QWidget(parent), m_user(customer), m_items(items), m_reports(reports)
    {
        setWindowTitle("Market (pirkėjas) – " + customer.name());
        resize(750, 550);

        m_availableTable = createTable({ "ID", "Pavadinimas", "Tipas", "Kaina (€)" });
        m_favoritesTable = createTable({ "ID", "Pavadinimas", "Tipas", "Kaina (€)" });
        m_purchasesTable = createTable({ "Pavadinimas", "Tipas", "Kaina (€)", "Data" });

        m_descriptionLabel = new QLabel;
        m_descriptionLabel->setWordWrap(true);
        m_descriptionLabel->setMinimumHeight(40);

        QPushButton* buyButton = new QPushButton("Pirkti");
        QPushButton* likeButton = new QPushButton("Patinka");
        QPushButton* buyFavoriteButton = new QPushButton("Pirkti");
        QPushButton* unlikeButton = new QPushButton("Pašalinti iš patikusių");

        QTabWidget* tabs = new QTabWidget;
        tabs->addTab(createTab(m_availableTable, { buyButton, likeButton }), "Parduodama");
        tabs->addTab(createTab(m_favoritesTable, { buyFavoriteButton, unlikeButton }), "Patikę");
        tabs->addTab(createTab(m_purchasesTable, {}), "Mano pirkiniai");

        QPushButton* logoutButton = new QPushButton("Atsijungti");

        QVBoxLayout* layout = new QVBoxLayout(this);
        layout->addWidget(tabs);
        layout->addWidget(m_descriptionLabel);
        layout->addWidget(logoutButton);

        connect(buyButton, &QPushButton::clicked, this, [this]() { buy(m_availableTable); });
        connect(buyFavoriteButton, &QPushButton::clicked, this, [this]() { buy(m_favoritesTable); });
        connect(likeButton, &QPushButton::clicked, this, [this]() { like(); });
        connect(unlikeButton, &QPushButton::clicked, this, [this]() { unlike(); });
        connect(logoutButton, &QPushButton::clicked, this, &QWidget::close);

        connect(m_availableTable, &QTableWidget::currentCellChanged, this,
            [this]() { showDescription(m_availableTable); });
        connect(m_favoritesTable, &QTableWidget::currentCellChanged, this,
            [this]() { showDescription(m_favoritesTable); });
        connect(tabs, &QTabWidget::currentChanged, this,
            [this]() { m_descriptionLabel->clear(); });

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

    static QWidget* createTab(QTableWidget* table, const std::vector<QPushButton*>& buttons)
    {
        QWidget* tab = new QWidget;
        QVBoxLayout* layout = new QVBoxLayout(tab);
        layout->addWidget(table);

        QHBoxLayout* buttonLayout = new QHBoxLayout;
        for (QPushButton* button : buttons)
            buttonLayout->addWidget(button);
        layout->addLayout(buttonLayout);

        return tab;
    }

    static void fillItems(QTableWidget* table, const std::vector<std::unique_ptr<Item>>& items)
    {
        table->setRowCount(static_cast<int>(items.size()));

        for (int row = 0; row < static_cast<int>(items.size()); ++row)
        {
            const Item& item = *items[row];
            table->setItem(row, 0, new QTableWidgetItem(QString::number(item.id())));
            table->setItem(row, 1, new QTableWidgetItem(item.title()));
            table->setItem(row, 2, new QTableWidgetItem(item.type()));
            table->setItem(row, 3, new QTableWidgetItem(QString::number(item.price(), 'f', 2)));
        }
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

    static int selectedId(QTableWidget* table)
    {
        int row = table->currentRow();
        if (row < 0)
            return -1;

        QTableWidgetItem* cell = table->item(row, 0);
        if (!cell)
            return -1;

        return cell->text().toInt();
    }

    void refresh()
    {
        fillItems(m_availableTable, m_items.availableItems());
        fillItems(m_favoritesTable, m_items.favoriteItems(m_user.id()));
        fillRows(m_purchasesTable, m_reports.purchasesOfCustomer(m_user.id()));
        m_descriptionLabel->clear();
    }

    void showDescription(QTableWidget* table)
    {
        int itemId = selectedId(table);
        if (itemId < 0)
        {
            m_descriptionLabel->clear();
            return;
        }

        QString text = m_items.descriptionOf(itemId);
        if (text.isEmpty())
            m_descriptionLabel->setText("Aprašymo nėra");
        else
            m_descriptionLabel->setText("Aprašymas: " + text);
    }

    void buy(QTableWidget* table)
    {
        int itemId = selectedId(table);
        if (itemId < 0)
        {
            QMessageBox::information(this, "Market", "Pasirinkite daiktą");
            return;
        }

        if (m_items.buyItem(itemId, m_user.id()))
        {
            QMessageBox::information(this, "Market", "Daiktas nupirktas");
            refresh();
        }
        else
        {
            QMessageBox::warning(this, "Market", "Nepavyko nupirkti");
        }
    }

    void like()
    {
        int itemId = selectedId(m_availableTable);
        if (itemId < 0)
        {
            QMessageBox::information(this, "Market", "Pasirinkite daiktą");
            return;
        }

        m_items.addFavorite(m_user.id(), itemId);
        refresh();
    }

    void unlike()
    {
        int itemId = selectedId(m_favoritesTable);
        if (itemId < 0)
        {
            QMessageBox::information(this, "Market", "Pasirinkite daiktą");
            return;
        }

        m_items.removeFavorite(m_user.id(), itemId);
        refresh();
    }

    const UserAccount& m_user;
    ICustomerItemRepository& m_items;
    IReportRepository& m_reports;
    QTableWidget* m_availableTable;
    QTableWidget* m_favoritesTable;
    QTableWidget* m_purchasesTable;
    QLabel* m_descriptionLabel;
};