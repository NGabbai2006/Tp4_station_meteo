#pragma once
#include "bdd.h"
#include <QObject>
#include "K8055VS/K8055Adapter.h"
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

	K8055Adapter* carteES = K8055Adapter::getInstance();

signals:
	void tensionMesuree(long valeurBrute, float tension);
	void aquisitionFini();
};