#include "station_meteo.h"



//---------------------------------------------------------------------------------------------
//* Constructeur : station_meteo, permet d'initialiser les variables et de connecter les signaux et slots
//* Paramètres :
//*  - QObject* parent : le parent de l'objet
//*
//* Valeur de retour : aucune
//---------------------------------------------------------------------------------------------
station_meteo::station_meteo(QObject* parent) : QObject(parent) {
    timer = new QTimer();
    timer->setSingleShot(true); // permet que le timer se lance une fois et donc a chaque fois que l'on lance l'acquisition il se relance
    QObject::connect(timer, &QTimer::timeout, this, &station_meteo::StopAcquisition);
}

//---------------------------------------------------------------------------------------------
//* Destructeur : ~station_meteo, permet de liberer la memoire 
//* Paramètres :
//*  - aucun
//*
//* Valeur de retour : aucun
//---------------------------------------------------------------------------------------------
station_meteo::~station_meteo() {
    QObject::disconnect(timer, &QTimer::timeout, this, &station_meteo::StopAcquisition);
	CloseDevice(); // ferme le port de communication avec la carte K8055D
}

//---------------------------------------------------------------------------------------------
//* Fonction qui permet 
//* Paramètres :
//*  - aucun
//*
//* Valeur de retour : bool : true si le port est ouvert, false sinon
//---------------------------------------------------------------------------------------------
bool station_meteo::LancerPort() { 
	OpenDevice(0); // ouvre le port de communication avec la carte K8055D , a modifier quand on aura la carte 
    if (1)
    {
        return true;
    }
    else
    {
        return false;
    }
}

//---------------------------------------------------------------------------------------------
//* Fonction qui permet de lancer l'acquisition 
//* Paramètres :
//*  - aucun
//*
//* Valeur de retour : aucune
//---------------------------------------------------------------------------------------------
void station_meteo::lancerAcquisition() {
    if ("pas ouvert") {
        return;
    }
    timer->start(300000); // Démarre le timer pour 5 minutes
}

//---------------------------------------------------------------------------------------------
//* Fonction qui permet d'arreter la lecture et d'envoyer un signal pour dire que l'acquisition est fini
//* Paramètres :
//*  - aucun
//*
//* Valeur de retour : aucune
//---------------------------------------------------------------------------------------------
void station_meteo::StopAcquisition() {
    emit aquisitionFini(); // signal pour dire que l'acquisition est fini
}

//---------------------------------------------------------------------------------------------
//* Fonction qui 
//* Paramètres :
//*  - aucun
//*
//* Valeur de retour : aucune
//---------------------------------------------------------------------------------------------
void station_meteo::onOpenDevice() {

}