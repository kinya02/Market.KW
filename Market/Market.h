#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_Market.h"

class Market : public QMainWindow
{
    Q_OBJECT

public:
    Market(QWidget *parent = nullptr);
    ~Market();

private:
    Ui::MarketClass ui;
};

