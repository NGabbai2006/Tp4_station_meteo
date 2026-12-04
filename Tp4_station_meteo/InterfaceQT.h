//*********************************************************************************************
//* Programme : InterfaceQT.h                                                Date : 27/11/2026
//*--------------------------------------------------------------------------------------------
//* Dernière mise à jour : 04/12/2026
//*
//* Programmeurs : Noah Gabbai , Valentin Sturm--Mailliez, (Teddy Becquet)       Classe : CIEL2
//*--------------------------------------------------------------------------------------------
//* But : créer la classe InterfaceQT
//* Programmes associés : "ui_InterfaceQT.h", "station_meteo.h"
//*********************************************************************************************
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
    void OnacquisitionEnCours(long , float , float);
    void OnacquisitionFini();

private:
    Ui::InterfaceQTClass ui;
    station_meteo meteo;
    bool verifbouton;
};

