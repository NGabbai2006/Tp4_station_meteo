#include "bdd.h"
#include <iostream>
bdd::bdd()
{
	db = QSqlDatabase::addDatabase("QMYSQL");
	//std::getenv();
	db.setHostName("");
	db.setUserName("");
	db.setPassword("");
	db.setDatabaseName("");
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