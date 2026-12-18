#include "taquin.h"
#include <iostream>

#include <queue>
#include <map>
#include <algorithm>
#include <cstdlib>
#include <cmath>

using namespace std;

taquin::taquin(int n, int k)
{
    taille = n;
    id_vide = taille * taille - 1;
    ligne_vide = id_vide / taille;
    colonne_vide = id_vide % taille;

    for (int i = 1; i < taille * taille; i++)
    {
        grille.push_back(i);
    }
    grille.push_back(0);

    melangerGrille(k);
}

std::vector<unsigned char> taquin::getGrille() const
{
    return grille;
}

bool taquin::deplacerCase(int id_click)
{
    vector<int> cases = casesValides();
    for(int i =0; i<int(cases.size());i++)
    {
        if (id_click == cases[i])
        {
            swap(grille[id_click], grille[id_vide]);
            id_vide = id_click;
            ligne_vide = id_vide / taille;
            colonne_vide = id_vide % taille;

            return true;
        }
    }
    return false;
}

std::vector<int> taquin::casesValides()
{
    std::vector<int> casesValides;
    for(int i = 0; i <taille*taille;i++)
    {
        int ligne_i = i / taille ;
        int colonne_i= i% taille;
        if ((abs(ligne_i - ligne_vide) + abs(colonne_i - colonne_vide) == 1) and (i!=id_vide))
        {
            casesValides.push_back(i);
        }
    }
    return casesValides;
}

void taquin::melangerGrille(int NbCoups)
{
    vector<int> cases = casesValides();
    int ancien_id = 0;
    for(int i =0;i<NbCoups;i++)
    {
        int id_rand = rand()%cases.size();
        //Ne pas refaire l'ancien coups
        while(id_rand == ancien_id)
        {
            id_rand = rand()%cases.size();
        }
        ancien_id = id_rand;
        deplacerCase(cases[id_rand]);
        cases = casesValides();
    }

    /* Empeche de finir sur config resolue avec le mélange*/
    while (estResolue())
    {
        vector<int> cases = casesValides();
        int id_rand = rand() % cases.size();
        deplacerCase(cases[id_rand]);
    }
}

bool taquin::estResolue()
{
    for(int i=0; i< taille*taille-1;i++)
    {
        if (grille[i] != 1+i)
        {
            return false;
        }
    }
    return true;
}

taquin::taquin(int n, std::vector<unsigned char> valeurs)
{
    taille = n;
    grille = valeurs;

    for (int i = 0; i < taille * taille; i++)
    {
        if (grille[i] == 0)
        {
            id_vide = i;
            break;
        }
    }

    ligne_vide = id_vide / taille;
    colonne_vide = id_vide % taille;
}

