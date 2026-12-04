//*********************************************************************************************
//* Programme : bdd.cpp                                                 Date : 27/11/2026
//*--------------------------------------------------------------------------------------------
//* Dernière mise à jour : 04/12/2026
//*
//* Programmeurs : Noah Gabbai , Valentin Sturm--Mailliez, (Teddy Becquet)       Classe : CIEL2
//*--------------------------------------------------------------------------------------------
//* But : ouvrir la connexion a la bdd et ajouter la temperature.
//* Programmes associés : bdd.h
//*********************************************************************************************


#include "bdd.h"
#include <iostream>
#include <QDir>


//---------------------------------------------------------------------------------------------
//* Fonction qui permet ouvre le .env et le lit 
//* Paramètres :
//*  - aucun
//*
//* Valeur de retour : QMap<QString, QString> config qui renvoie les valeur du .env
//---------------------------------------------------------------------------------------------
QMap<QString, QString> readENV() {
	QFile fichier(".env");
	QMap<QString, QString> config;
	if (!fichier.open(QIODevice::ReadOnly | QIODevice::Text)) {
		qDebug() << "impossible d'ouvrir le fichier";
		return config;
	}

	QTextStream flux(&fichier);

	while (!flux.atEnd()) {
		QString ligne = flux.readLine().trimmed();
		if (ligne.isEmpty() || ligne.startsWith('#'))
			continue;
		qDebug() << flux.readLine();
		QStringList parties = ligne.split('=');
		if (parties.size() == 2)
			config[parties[0].trimmed()] = parties[1].trimmed();
	}
	fichier.close();
	return config;
}

//---------------------------------------------------------------------------------------------
//* Constructeur, ouvre la connextion a la base de donnée
//* Paramètres :
//*  - aucun
//*
//* Valeur de retour : aucune
//---------------------------------------------------------------------------------------------
bdd::bdd()
{
	db = QSqlDatabase::addDatabase("QMYSQL");
	QMap<QString, QString> config = readENV();
	db.setHostName(config["BDDIP"]);
	db.setUserName(config["BDDUSER"]);
	db.setPassword(config["BDDPASSWORD"]);
	db.setDatabaseName(config["BDDTABLE"]);
	if (db.open()) {
		qDebug() << "connection réussi";
		return;
	}
	else {
		qDebug() << "connection raté putain de merde casse les couilles";
		return;
	}
};


//---------------------------------------------------------------------------------------------
//* Destructeur , ferme la connexion a la bdd
//* Paramètres :
//*  - aucun
//*
//* Valeur de retour : aucune
//---------------------------------------------------------------------------------------------
bdd::~bdd() {
	db.close();
}

//---------------------------------------------------------------------------------------------
//* Fonction qui permet ajoute la temperature recu par le classe station_meteo
//* Paramètres :
//*  - float valeur
//*
//* Valeur de retour : aucune
//---------------------------------------------------------------------------------------------
void bdd::OnReceiveData(float valeur) {

	QSqlQuery query;
	query.prepare("INSERT INTO Temperature (temperatureEnC) VALUES (:temp)");
	query.bindValue(":temp", valeur);
	if (query.exec()) {
		qDebug() << "insertion réussi";
	}
	else {
		qDebug() << "insertion raté : putain de bdd de fils de pute incapable de faire une requete correctement!!!!!!!!!!";
	}

}