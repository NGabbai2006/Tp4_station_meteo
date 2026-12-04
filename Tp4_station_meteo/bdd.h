//*********************************************************************************************
//* Programme : bdd.h                                                 Date : 27/11/2026
//*--------------------------------------------------------------------------------------------
//* Dernière mise à jour : 04/12/2026
//*
//* Programmeurs : Noah Gabbai , Valentin Sturm--Mailliez, (Teddy Becquet)       Classe : CIEL2
//*--------------------------------------------------------------------------------------------
//* But : créer la classe bdd
//* Programmes associés : aucun
//*********************************************************************************************

#pragma once
#include "qsqldatabase.h"
#include <QSqlQuery>
#include <qdebug.h>
#include <QFile>
#include <QIODevice>

class bdd {

public:
	bdd();
	~bdd();
	void OnReceiveData(float valeur);

private:
	QSqlDatabase db;
};
