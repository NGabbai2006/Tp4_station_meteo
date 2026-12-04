#pragma once
#include "qsqldatabase.h"
#include <QSqlQuery>
#include <qdebug.h>
#include <QFile>
#include <QIODevice>

class bdd {

public : 
	bdd();
	~bdd();
	void OnReceiveData(float valeur);

private : 
	QSqlDatabase db;
};

