#pragma once

#include <QDialog>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QComboBox>
#include <QPushButton>
#include <QFormLayout>

class AddItemDialog : public QDialog
{
public:
    AddItemDialog(QWidget* parent = nullptr)
        : QDialog(parent)
    {
        setWindowTitle("Naujas daiktas");

        m_titleEdit = new QLineEdit;
        m_descriptionEdit = new QLineEdit;

        m_priceEdit = new QDoubleSpinBox;
        m_priceEdit->setRange(0.01, 100000);
        m_priceEdit->setDecimals(2);
        m_priceEdit->setSuffix(" €");

        m_typeCombo = new QComboBox;
        m_typeCombo->addItem("Drabužiai", "clothing");
        m_typeCombo->addItem("Elektronika", "electronics");
        m_typeCombo->addItem("Knyga", "book");

        QPushButton* saveButton = new QPushButton("Išsaugoti");

        QFormLayout* layout = new QFormLayout(this);
        layout->addRow("Pavadinimas", m_titleEdit);
        layout->addRow("Aprašymas", m_descriptionEdit);
        layout->addRow("Kaina", m_priceEdit);
        layout->addRow("Tipas", m_typeCombo);
        layout->addRow(saveButton);

        connect(saveButton, &QPushButton::clicked, this, [this]()
            {
                if (!m_titleEdit->text().trimmed().isEmpty())
                    accept();
            });
    }

    QString title() const { return m_titleEdit->text().trimmed(); }
    QString description() const { return m_descriptionEdit->text().trimmed(); }
    double price() const { return m_priceEdit->value(); }
    QString type() const { return m_typeCombo->currentData().toString(); }

private:
    QLineEdit* m_titleEdit;
    QLineEdit* m_descriptionEdit;
    QDoubleSpinBox* m_priceEdit;
    QComboBox* m_typeCombo;
};