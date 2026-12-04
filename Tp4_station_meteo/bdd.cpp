#include "bdd.h"
#include <iostream>
#include <QDir>
QMap<QString, QString> readENV() {
	QFile fichier(".env1");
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

bdd::bdd()
{
	db = QSqlDatabase::addDatabase("QODBC");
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

bdd::~bdd() {
	db.close();
}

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