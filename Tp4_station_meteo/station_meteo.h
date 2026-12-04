#pragma once
#include "bdd.h"
#include <QObject>
#include "../source_bcb/K8055D.h"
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

signals:
	void tensionMesuree(long valeurBrute, float tension);
	void aquisitionFini();
};
