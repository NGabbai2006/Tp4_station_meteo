//*********************************************************************************************
//* Programme :  InterfaceQT.cpp                                               Date : 27/11/2026
//*--------------------------------------------------------------------------------------------
//* Dernière mise à jour : 04/12/2026
//*
//* Programmeurs : Noah Gabbai , Valentin Sturm--Mailliez, (Teddy Becquet)       Classe : CIEL2
//*--------------------------------------------------------------------------------------------
//* But : gérer et afficher l'interface
//* Programmes associés : "InterfaceQT.h"
//*********************************************************************************************
#include "InterfaceQT.h"

//---------------------------------------------------------------------------------------------
//* Construteur de la classe  
//* Paramètres :
//*  - aucun
//*
//* Valeur de retour : aucune
//---------------------------------------------------------------------------------------------
InterfaceQT::InterfaceQT(QWidget *parent)
    : QMainWindow(parent), meteo()
{
	ui.setupUi(this);
	QObject::connect(&meteo, &station_meteo::tensionMesuree, this, &InterfaceQT::OnacquisitionEnCours);
	QObject::connect(&meteo, &station_meteo::aquisitionFini, this, &InterfaceQT::OnacquisitionFini);
	verifbouton = false;
}

//---------------------------------------------------------------------------------------------
//* Destructeur de la classe
//* Paramètres :
//*  - aucun
//*
//* Valeur de retour : aucune
//---------------------------------------------------------------------------------------------
InterfaceQT::~InterfaceQT()
{

}

//---------------------------------------------------------------------------------------------
//* Fonction qui permet de lancer l'aquisition quand le bouton est cliqué
//* Paramètres :
//*  - aucun
//*
//* Valeur de retour : aucune
//---------------------------------------------------------------------------------------------
void InterfaceQT::OnBoutonAcquisitionClicked()
{
	if (verifbouton) {
		ui.label_infoConnexion->setText("Acquisition en cours...");
		return;
	}
    int adr = ui.lineEdit_valeur->text().toInt();
	const long adresse = static_cast<long>(adr);
    if (adresse < 0 || adresse > 3) {
        ui.label_infoConnexion->setText("Adresse invalide (0, 3)");
        return;
    }

    if (!meteo.LancerPort(adresse)) {
        ui.label_infoConnexion->setText("Adresse introuvable");
        return;
    }

    ui.label_infoConnexion->setText("Station connectée");
	verifbouton = true;
    meteo.lancerAcquisition();
}

//---------------------------------------------------------------------------------------------
//* Fonction qui permet affiche les données recu par le capteur
//* Paramètres :
//*  - long valeurBrute , float tension , float temperature
//*
//* Valeur de retour : aucune
//---------------------------------------------------------------------------------------------
void InterfaceQT::OnacquisitionEnCours(long valeurBrute, float tension, float temperature)
{
	const QString texte = "Valeur brute : " + QString::number(valeurBrute) + "  Tension : " + QString::number(tension) + " V  Temperature : " + QString::number(temperature) + "°C";
	ui.plainTextEdit_donnee->appendPlainText(texte);
}

//---------------------------------------------------------------------------------------------
//* Fonction qui dit que l'acquisiti est fini
//* Paramètres :
//*  - aucun
//*
//* Valeur de retour : aucune
//---------------------------------------------------------------------------------------------
void InterfaceQT::OnacquisitionFini()
{
	ui.plainTextEdit_donnee->appendPlainText("================Acquisition terminee.=======================");
	verifbouton = false;
}
