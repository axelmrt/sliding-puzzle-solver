#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QApplication>
#include <QMessageBox>

#include "fileload.h"
#include <QFileDialog>
#include <stdexcept>
#include <chrono>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentIndex(0);

}

MainWindow::~MainWindow()
{
    delete jeu;
    delete ui;
}

void MainWindow::on_playButton_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
}

void MainWindow::on_backButton_clicked()
{
    ui->stackedWidget->setCurrentIndex(0);
}

void MainWindow::on_backButton_2_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
}

void MainWindow::on_backButton_3_clicked()
{
    if(!modeAide)
    {
        ui->backButton_3->setText("Retour");
        ui->helpButton->setEnabled(true);
        ui->stackedWidget->setCurrentIndex(2);
    }
    else
    {
        modeAide = false;
        //Reactivation du mode Aide
        ui->helpButton->setEnabled(true);
        for(QPushButton *button :cases)
        {
            button->setAttribute(Qt::WA_TransparentForMouseEvents, false);
            button->setEnabled(true);
        }
        //Blocage de l'affichage du nombre de coups restants
        ui->coupsrestantsLabel->setText("");
        //Affichage du passage dans le nouveau mode
        ui->modeLabel->setText("Mode Manuel");
        //Changement des textes sur les boutons
        ui->helpButton->setText("Aide");
        ui->backButton_3->setText("Retour");

    }
}


void MainWindow::on_newgameButton_clicked()
{
    ui->stackedWidget->setCurrentIndex(2);
}

void MainWindow::actualiserGrille()
{
    std::vector<unsigned char> grille = jeu->getGrille();

    //Mise a jours du nombre de coups restants si on est dans le mode Aide
    if(modeAide){
        ui->coupsrestantsLabel->setText("Coups restants minimum : " + QString::number(s.getNombreCoups()));
    }
    ui->coupsLabel->setText("Coups : " + QString::number(compteurCoups));

    for (int i = 0; i < int(cases.size()); i++)
    {
        if (grille[i] == 0)
            cases[i]->setText("");
        else
            cases[i]->setText(QString::number(int(grille[i])));
    }
}

void MainWindow::mouvement(int i)
{
        if (jeu->deplacerCase(i))
        {
            compteurCoups++;

            actualiserGrille();

            if (jeu->estResolue())
            {
                for (QPushButton *button : cases)
                {
                    button->setEnabled(false);
                }
                modeAide = false;
                ui->backButton_3->setText("Nouvelle Partie");
                ui->helpButton->setEnabled(false);

                QMessageBox::information(
                    this,
                    "Victoire !",
                    "Félicitations ! Vous avez résolu le taquin en "
                        + QString::number(compteurCoups) + " coups !"
                        + "\nLe nombre minimal de Coups était de : "
                        + QString::number(nb_minimalCoups)
                );
            }
        }
}

void MainWindow::on_launchgameButton_clicked()
{
    int taille = ui->gridsize->value();
    int MixCount = ui->mixCount->value();
    if (jeu != nullptr)
    {
        delete jeu;
    }

    for (QPushButton *bouton : cases)
    {
        ui->gamegrid->removeWidget(bouton);
        delete bouton;
    }
    cases.clear();
    compteurCoups = 0;
    ui->coupsLabel->setText("Coups : 0");

    jeu = new taquin(taille, MixCount);
    s.resoudre(jeu->getGrille(),taille);
    nb_minimalCoups = s.getNombreCoups();

    //Tant que le mode Aide n'est pas activé alors pas de texte sur les coups restants et le mode en Manuel
    ui->coupsrestantsLabel->setText("");
    ui->modeLabel->setText("Mode Manuel");


    ui->stackedWidget->setCurrentIndex(3);
    std::vector<unsigned char> grille = jeu->getGrille();
    for (int i = 0; i<taille*taille;i++)
    {
        QPushButton *bouton = new QPushButton();
        if (grille[i] == 0)
            bouton->setText("");
        else
            bouton->setText(QString::number(int(grille[i])));
        bouton->setMinimumSize(60, 60);
        int ligne = i / taille;
        int colonne = i % taille;
        ui->gamegrid->addWidget(bouton, ligne, colonne);
        cases.push_back(bouton);

        connect(bouton, &QPushButton::clicked, this, [this, i](){mouvement(i);});

    }

}



void MainWindow::on_loadButton_clicked()
{
    QString chemin = QFileDialog::getOpenFileName(
        this,
        "Choisir un fichier de taquin",
        "",
        "Fichiers texte (*.txt);;Tous les fichiers (*)"
        );

    if (chemin.isEmpty())
        return;

    // Début du chronométrage
    auto debut = std::chrono::steady_clock::now();



    try
    {
        QByteArray cheminConverti = chemin.toLocal8Bit();

        // Chargement du fichier
        int taille;
        std::vector<unsigned char> grille = chargerFichier(cheminConverti.constData(), taille);

        bool resultat = s.resoudre(grille, taille);

        // Application de A*
        if (!resultat)
        {
            throw std::runtime_error("Grille non resoluble");
        }

        // Fin du chronométrage
        auto fin = std::chrono::steady_clock::now();

        double temps =
            std::chrono::duration<double>(fin - debut).count();

        QMessageBox::information(
            this,
            "Chargement réussi",
            "Grille valide et resoluble.\nTemps : "
                + QString::number(temps, 'f', 6)
                + " secondes" + "\nNombres de Coups : " + QString::number(s.getNombreCoups())
            );
    }
    catch (const std::exception& e)
    {
        auto fin = std::chrono::steady_clock::now();

        double temps = std::chrono::duration<double>(fin - debut).count();

        QMessageBox::warning(
            this,
            "Erreur",
            QString::fromUtf8(e.what())
                + "\nTemps : "
                + QString::number(temps, 'f', 6)
                + " secondes"
            );
    }
}





void MainWindow::on_helpButton_clicked()
{


    //Si on est pas dans le mode Aide
    if(!modeAide)
    {
        //Desactivation du jeu Manuel
        for(QPushButton *button :cases)
        {
            button->setAttribute(Qt::WA_TransparentForMouseEvents, true);
        }

        if (s.resoudre(jeu->getGrille(),ui->gridsize->value()))
        {
            modeAide = true;
            //Affichage du nombre de coups restants
            ui->coupsrestantsLabel->setText("Coups restants minimum : " + QString::number(s.getNombreCoups()));
            //Affichage du passage dans le nouveau mode
            ui->modeLabel->setText("Mode Aide");
            //Changement des textes sur les boutons
            ui->helpButton->setText("Coup Suivant");
            ui->backButton_3->setText("Quitter l'Aide");
        }
        else
        {
            QMessageBox::warning(this,"Résolution","Aucune solution trouvée.");
        }
    }
    //Si on est déjà dans le mode Aide le bouton doit jouer les coups
    else
    {
        //Récupération du première élément
        int coup = s.coupsuivant();

        mouvement(coup);

    }

}

void MainWindow::on_leaveButton_clicked()
{
    QApplication::quit();
}
