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
	bool LancerPort();
	void onOpenDevice();
	// aquisition 
	void lancerAcquisition();
	void StopAcquisition();


private:
	QTimer* timer; // timer pour l'acquisition

signals:
	void readyRead();
	void aquisitionFini();

};