#include "station_meteo.h"

//---------------------------------------------------------------------------------------------
//* Constructeur : station_meteo, permet d'initialiser les variables et de connecter les signaux et slots
//* Paramètres :
//*  - QObject* parent : le parent de l'objet
//*
//* Valeur de retour : aucune
//---------------------------------------------------------------------------------------------
station_meteo::station_meteo(QObject* parent) : QObject(parent), BDD() {
    timer = new QTimer(this);
    timer->setSingleShot(true);
    QObject::connect(timer, &QTimer::timeout, this, &station_meteo::StopAcquisition);

    timerMesure = new QTimer(this);
    QObject::connect(timerMesure, &QTimer::timeout, this, &station_meteo::lireCapteur);

}

//---------------------------------------------------------------------------------------------
//* Destructeur : ~station_meteo, permet de liberer la memoire 
//* Paramètres :
//*  - aucun
//*
//* Valeur de retour : aucun
//---------------------------------------------------------------------------------------------
station_meteo::~station_meteo() {
    timer->stop();
    timerMesure->stop();
    if (OpenSM) {
        carteES->CloseDevice();
        K8055Adapter::freeInstance();
    }
}

//---------------------------------------------------------------------------------------------
//* Fonction qui permet lancer la connexion avec la sation meteo 
//* Paramètres :
//*  - long adresse : l'adresse de la station meteo (par defaut 0)
//*
//* Valeur de retour : bool : true si la connexion est ouverte, false sinon
//---------------------------------------------------------------------------------------------
bool station_meteo::LancerPort(long adresse) {
    if (OpenSM) {
        return true;
    }
    long resultat = carteES->OpenDevice(adresse);
    if (resultat < 0) {
        qDebug() << "Erreur , l'adresse : " << adresse;
        OpenSM = false;
    }
    else {
        qDebug() << "ouvert, adresse :" << adresse;
        OpenSM = true;
    }
    return OpenSM;
}

//---------------------------------------------------------------------------------------------
//* Fonction qui permet de lancer l'acquisition 
//* Paramètres :
//*  - aucun
//*
//* Valeur de retour : aucune
//---------------------------------------------------------------------------------------------
void station_meteo::lancerAcquisition() {
    if (!OpenSM) {
        qDebug() << "La connexion doit être ouverte";
        return;
    }
    timerMesure->start(5000); // 5 secondes
    timer->start(300000); // 5 minutes
}

//---------------------------------------------------------------------------------------------
//* Fonction qui permet d'arreter la lecture et d'envoyer un signal pour dire que l'acquisition est fini
//* Paramètres :
//*  - aucun
//*
//* Valeur de retour : aucune
//---------------------------------------------------------------------------------------------
void station_meteo::StopAcquisition() {
    timerMesure->stop();
    emit aquisitionFini();
}

void station_meteo::lireCapteur() {
    const long valeur = carteES->ReadAnalogChannel(1);
    const float tension = static_cast<float>(valeur) * 5.0 / 255.0; // permet de convertir la valeur (en long) en tension (en float), calcule a verif je suis pas sur
    const float temperature = tension*18-30;
    qDebug() << "Canal analogique : " << valeur << " soit : " << tension << "V";
    emit tensionMesuree(valeur, tension, temperature);
    //BDD.OnReceiveData(temperature);
}
