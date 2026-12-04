//*********************************************************************************************
//* Programme :  main.cpp                                               Date : 27/11/2026
//*--------------------------------------------------------------------------------------------
//* Dernière mise à jour : 04/12/2026
//*
//* Programmeurs : Noah Gabbai , Valentin Sturm--Mailliez, (Teddy Becquet)       Classe : CIEL2
//*--------------------------------------------------------------------------------------------
//* But : lance le programme
//* Programmes associés : "InterfaceQT.h"
//*********************************************************************************************

#include "InterfaceQT.h"
#include <QtWidgets/QApplication>

int main(int argc, char* argv[]) {

	QApplication app(argc, argv);
	InterfaceQT window;
	window.show();
	return app.exec();
}