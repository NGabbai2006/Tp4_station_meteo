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

private slots:
    void OnBoutonAcquisitionClicked();
    void OnacquisitionEnCours(long valeurBrute, float tension);
    void OnacquisitionFini();

private:
    Ui::InterfaceQTClass ui;
    station_meteo meteo;
    bool verifbouton;
};

