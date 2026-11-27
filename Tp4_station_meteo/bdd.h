#pragma once
#include "qsqldatabase.h"
#include <QSqlQuery>
#include <qdebug.h>
class bdd {

public : 
	bdd();
	~bdd();
	void OnReceiveData(int valeur);

private : 
	QSqlDatabase db;
};

