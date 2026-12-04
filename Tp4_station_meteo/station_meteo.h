//*********************************************************************************************
//* Programme :  station_meteo.h                                               Date : 27/11/2026
//*--------------------------------------------------------------------------------------------
//* Dernière mise à jour : 04/12/2026
//*
//* Programmeurs : Noah Gabbai , Valentin Sturm--Mailliez, (Teddy Becquet)       Classe : CIEL2
//*--------------------------------------------------------------------------------------------
//* But : créer la classe station_meteo
//* Programmes associés : "K8055Adapter.h", "bdd.h"
//*********************************************************************************************

#pragma once
#include "bdd.h"
#include <QObject>
#include "K8055Adapter.h"
#include <QTimer>
#include <QDebug>

class station_meteo : public QObject
{
	Q_OBJECT
public:
	station_meteo(QObject* parent = nullptr);
	~station_meteo();
	bool LancerPort(long adresse = 0);
	void lancerAcquisition();
	void StopAcquisition();

private slots:
	void lireCapteur();

private:
	QTimer* timer;
	QTimer* timerMesure;
	bool OpenSM = false;
	bdd BDD;
	K8055Adapter* carteES = K8055Adapter::getInstance();;

signals:
	void tensionMesuree(long , float ,float);
	void aquisitionFini();
};