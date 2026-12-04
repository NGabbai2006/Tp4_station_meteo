#include "InterfaceQT.h"

InterfaceQT::InterfaceQT(QWidget *parent)
    : QMainWindow(parent), meteo()
{
	ui.setupUi(this);
	QObject::connect(&meteo, &station_meteo::tensionMesuree, this, &InterfaceQT::OnacquisitionEnCours);
	QObject::connect(&meteo, &station_meteo::aquisitionFini, this, &InterfaceQT::OnacquisitionFini);
	verifbouton = false;
}

InterfaceQT::~InterfaceQT()
{

}

void InterfaceQT::OnBoutonAcquisitionClicked()
{
	if (verifbouton) {
		ui.label_infoConnexion->setText("Acquisition en cours...");
		return;
	}
    int adr = ui.lineEdit_valeur->text().toInt();
	const long adresse = static_cast<long>(adr);
    if (adresse < 0 || adresse > 3) {
        ui.label_infoConnexion->setText("Adresse invalide (0 à 3)");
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

void InterfaceQT::OnacquisitionEnCours(long valeurBrute, float tension)
{
	const QString texte = "Valeur brute : " + QString::number(valeurBrute) + " Tension : " + QString::number(tension) + " V  Temperature : " + QString::number(1) + " °C"; // a remplacer par la temperature
	ui.plainTextEdit_donnee->appendPlainText(texte);
}

void InterfaceQT::OnacquisitionFini()
{
	ui.plainTextEdit_donnee->appendPlainText("================Acquisition terminee.=======================");
	verifbouton = false;
}
