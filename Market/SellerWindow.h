#pragma once

#include <QWidget>
#include <QTableWidget>
#include <QHeaderView>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QInputDialog>
#include "UserAccount.h"
#include "ISellerItemRepository.h"
#include "AddItemDialog.h"

class SellerWindow : public QWidget
{
public:
    SellerWindow(const UserAccount& seller, ISellerItemRepository& repository, QWidget* parent = nullptr)
        : QWidget(parent), m_user(seller), m_repository(repository)
    {
        setWindowTitle("Market (pardavėjas) – " + seller.name());
        resize(750, 450);

        m_table = new QTableWidget;
        m_table->setColumnCount(5);
        m_table->setHorizontalHeaderLabels({ "ID", "Pavadinimas", "Tipas", "Kaina (€)", "Komisinis (€)" });
        m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
        m_table->setSelectionMode(QAbstractItemView::SingleSelection);
        m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
        m_table->horizontalHeader()->setStretchLastSection(true);

        QPushButton* addButton = new QPushButton("Pridėti daiktą");
        QPushButton* priceButton = new QPushButton("Keisti kainą");
        QPushButton* removeButton = new QPushButton("Šalinti daiktą");
        QPushButton* logoutButton = new QPushButton("Atsijungti");

        QHBoxLayout* buttons = new QHBoxLayout;
        buttons->addWidget(addButton);
        buttons->addWidget(priceButton);
        buttons->addWidget(removeButton);
        buttons->addWidget(logoutButton);

        QVBoxLayout* layout = new QVBoxLayout(this);
        layout->addWidget(m_table);
        layout->addLayout(buttons);

        connect(addButton, &QPushButton::clicked, this, [this]() { addItem(); });
        connect(priceButton, &QPushButton::clicked, this, [this]() { changePrice(); });
        connect(removeButton, &QPushButton::clicked, this, [this]() { removeSelected(); });
        connect(logoutButton, &QPushButton::clicked, this, &QWidget::close);

        refresh();
    }

private:
    void refresh()
    {
        auto items = m_repository.itemsOfSeller(m_user.id());
        m_table->setRowCount(static_cast<int>(items.size()));

        for (int row = 0; row < static_cast<int>(items.size()); ++row)
        {
            const Item& item = *items[row];
            m_table->setItem(row, 0, new QTableWidgetItem(QString::number(item.id())));
            m_table->setItem(row, 1, new QTableWidgetItem(item.title()));
            m_table->setItem(row, 2, new QTableWidgetItem(item.type()));
            m_table->setItem(row, 3, new QTableWidgetItem(QString::number(item.price(), 'f', 2)));
            m_table->setItem(row, 4, new QTableWidgetItem(QString::number(item.fee(), 'f', 2)));
        }
    }

    void addItem()
    {
        AddItemDialog dialog(this);
        if (dialog.exec() != QDialog::Accepted)
            return;

        if (m_repository.addItem(dialog.title(), dialog.description(),
            dialog.price(), dialog.type(), m_user.id()))
            refresh();
        else
            QMessageBox::warning(this, "Market", "Nepavyko pridėti daikto");
    }

    void changePrice()
    {
        int row = m_table->currentRow();
        if (row < 0)
        {
            QMessageBox::information(this, "Market", "Pasirinkite daiktą");
            return;
        }

        int itemId = m_table->item(row, 0)->text().toInt();
        double current = m_table->item(row, 3)->text().toDouble();

        bool ok = false;
        double price = QInputDialog::getDouble(this, "Kaina", "Nauja kaina (€)",
            current, 0.01, 100000, 2, &ok);
        if (!ok)
            return;

        if (m_repository.updatePrice(itemId, price))
            refresh();
        else
            QMessageBox::warning(this, "Market", "Nepavyko pakeisti kainos");
    }

    void removeSelected()
    {
        int row = m_table->currentRow();
        if (row < 0)
        {
            QMessageBox::information(this, "Market", "Pasirinkite daiktą");
            return;
        }

        int itemId = m_table->item(row, 0)->text().toInt();

        auto answer = QMessageBox::question(this, "Market", "Ar tikrai šalinti daiktą?");
        if (answer != QMessageBox::Yes)
            return;

        if (m_repository.removeItem(itemId))
            refresh();
        else
            QMessageBox::warning(this, "Market", "Nepavyko pašalinti");
    }

    const UserAccount& m_user;
    ISellerItemRepository& m_repository;
    QTableWidget* m_table;
};