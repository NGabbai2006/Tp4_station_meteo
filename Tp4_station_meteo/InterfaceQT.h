#pragma once
#pragma warning (disable : 4996)
#include <QtWidgets/QMainWindow>
#include "ui_InterfaceQT.h"
#include "station_meteo.h"

class InterfaceQT : public QMainWindow
{
    Q_OBJECT

public:
    InterfaceQT(QWidget *parent = nullptr);
    ~InterfaceQT();

private:
    Ui::InterfaceQTClass ui;
};

