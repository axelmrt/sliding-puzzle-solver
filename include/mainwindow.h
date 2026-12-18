#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <vector>
#include "taquin.h"
#include "solver.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_playButton_clicked();
    void on_backButton_clicked();
    void on_backButton_2_clicked();
    void on_backButton_3_clicked();
    void on_leaveButton_clicked();
    void on_newgameButton_clicked();
    void on_launchgameButton_clicked();
    void on_loadButton_clicked();
    void on_helpButton_clicked();
    void mouvement(int i);

private:
    Ui::MainWindow *ui;
    std::vector<QPushButton*> cases;
    taquin *jeu = nullptr;
    SolveurAStar s;
    int compteurCoups = 0;
    int nb_minimalCoups = 0;
    void actualiserGrille();
    bool modeAide = false;
};

#endif // MAINWINDOW_H
