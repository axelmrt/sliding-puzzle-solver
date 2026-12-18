/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.4.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QStackedWidget *stackedWidget;
    QWidget *Accueil;
    QPushButton *playButton;
    QPushButton *leaveButton;
    QWidget *PreGame;
    QPushButton *newgameButton;
    QPushButton *loadButton;
    QPushButton *backButton;
    QWidget *GameConfig;
    QSpinBox *gridsize;
    QLabel *gridtext;
    QPushButton *backButton_2;
    QPushButton *launchgameButton;
    QLabel *gridtext_2;
    QSpinBox *mixCount;
    QWidget *Game;
    QWidget *gridLayoutWidget;
    QGridLayout *gamegrid;
    QPushButton *backButton_3;
    QPushButton *helpButton;
    QLabel *coupsLabel;
    QLabel *coupsrestantsLabel;
    QLabel *modeLabel;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        stackedWidget = new QStackedWidget(centralwidget);
        stackedWidget->setObjectName("stackedWidget");
        stackedWidget->setGeometry(QRect(180, 110, 411, 351));
        stackedWidget->setAutoFillBackground(false);
        Accueil = new QWidget();
        Accueil->setObjectName("Accueil");
        playButton = new QPushButton(Accueil);
        playButton->setObjectName("playButton");
        playButton->setGeometry(QRect(180, 110, 80, 23));
        leaveButton = new QPushButton(Accueil);
        leaveButton->setObjectName("leaveButton");
        leaveButton->setGeometry(QRect(180, 190, 80, 23));
        stackedWidget->addWidget(Accueil);
        PreGame = new QWidget();
        PreGame->setObjectName("PreGame");
        newgameButton = new QPushButton(PreGame);
        newgameButton->setObjectName("newgameButton");
        newgameButton->setGeometry(QRect(150, 100, 151, 21));
        loadButton = new QPushButton(PreGame);
        loadButton->setObjectName("loadButton");
        loadButton->setGeometry(QRect(160, 140, 121, 21));
        backButton = new QPushButton(PreGame);
        backButton->setObjectName("backButton");
        backButton->setGeometry(QRect(180, 220, 80, 23));
        stackedWidget->addWidget(PreGame);
        GameConfig = new QWidget();
        GameConfig->setObjectName("GameConfig");
        gridsize = new QSpinBox(GameConfig);
        gridsize->setObjectName("gridsize");
        gridsize->setGeometry(QRect(220, 100, 51, 51));
        gridsize->setMinimum(3);
        gridsize->setMaximum(4);
        gridtext = new QLabel(GameConfig);
        gridtext->setObjectName("gridtext");
        gridtext->setGeometry(QRect(110, 120, 101, 20));
        backButton_2 = new QPushButton(GameConfig);
        backButton_2->setObjectName("backButton_2");
        backButton_2->setGeometry(QRect(180, 230, 80, 23));
        launchgameButton = new QPushButton(GameConfig);
        launchgameButton->setObjectName("launchgameButton");
        launchgameButton->setGeometry(QRect(160, 180, 121, 23));
        gridtext_2 = new QLabel(GameConfig);
        gridtext_2->setObjectName("gridtext_2");
        gridtext_2->setGeometry(QRect(80, 60, 131, 20));
        mixCount = new QSpinBox(GameConfig);
        mixCount->setObjectName("mixCount");
        mixCount->setGeometry(QRect(220, 40, 51, 51));
        mixCount->setMinimum(1);
        mixCount->setMaximum(200);
        mixCount->setValue(20);
        stackedWidget->addWidget(GameConfig);
        Game = new QWidget();
        Game->setObjectName("Game");
        gridLayoutWidget = new QWidget(Game);
        gridLayoutWidget->setObjectName("gridLayoutWidget");
        gridLayoutWidget->setGeometry(QRect(70, 50, 291, 261));
        gamegrid = new QGridLayout(gridLayoutWidget);
        gamegrid->setObjectName("gamegrid");
        gamegrid->setContentsMargins(0, 0, 0, 0);
        backButton_3 = new QPushButton(Game);
        backButton_3->setObjectName("backButton_3");
        backButton_3->setGeometry(QRect(160, 320, 101, 23));
        helpButton = new QPushButton(Game);
        helpButton->setObjectName("helpButton");
        helpButton->setGeometry(QRect(180, 20, 80, 23));
        coupsLabel = new QLabel(Game);
        coupsLabel->setObjectName("coupsLabel");
        coupsLabel->setGeometry(QRect(0, 10, 161, 20));
        coupsrestantsLabel = new QLabel(Game);
        coupsrestantsLabel->setObjectName("coupsrestantsLabel");
        coupsrestantsLabel->setGeometry(QRect(0, 30, 181, 20));
        modeLabel = new QLabel(Game);
        modeLabel->setObjectName("modeLabel");
        modeLabel->setGeometry(QRect(310, 6, 91, 21));
        stackedWidget->addWidget(Game);
        MainWindow->setCentralWidget(centralwidget);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        stackedWidget->setCurrentIndex(2);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "TAQUIN", nullptr));
        playButton->setText(QCoreApplication::translate("MainWindow", "Jouer", nullptr));
        leaveButton->setText(QCoreApplication::translate("MainWindow", "Quitter", nullptr));
        newgameButton->setText(QCoreApplication::translate("MainWindow", "Nouvelle partie", nullptr));
        loadButton->setText(QCoreApplication::translate("MainWindow", "Charger une grille", nullptr));
        backButton->setText(QCoreApplication::translate("MainWindow", "Retour", nullptr));
        gridtext->setText(QCoreApplication::translate("MainWindow", "Taille de la grille", nullptr));
        backButton_2->setText(QCoreApplication::translate("MainWindow", "Retour", nullptr));
        launchgameButton->setText(QCoreApplication::translate("MainWindow", "Lancer la partie", nullptr));
        gridtext_2->setText(QCoreApplication::translate("MainWindow", "Nombre de m\303\251lange", nullptr));
        backButton_3->setText(QCoreApplication::translate("MainWindow", "Retour", nullptr));
        helpButton->setText(QCoreApplication::translate("MainWindow", "Aide", nullptr));
        coupsLabel->setText(QCoreApplication::translate("MainWindow", "TextLabel", nullptr));
        coupsrestantsLabel->setText(QCoreApplication::translate("MainWindow", "TextLabel", nullptr));
        modeLabel->setText(QCoreApplication::translate("MainWindow", "Mode ", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
