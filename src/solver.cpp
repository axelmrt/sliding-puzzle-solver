
#include "solver.h"

#include <queue>
#include <map>
#include <algorithm>
#include <cmath>
#include <iostream>

using namespace std;


// ==================================================
// DISTANCE DE MANHATTAN
// ==================================================

int SolveurAStar::distanceManhattan(
    const vector<unsigned char>& etat,
    int taille
) const
{
    int distance = 0;

    for (int i = 0; i < taille * taille; i++)
    {
        int valeur = etat[i];

        // La case vide ne compte pas
        if (valeur == 0)
            continue;

        // Position actuelle
        int ligneActuelle = i / taille;
        int colonneActuelle = i % taille;

        // Position finale
        int positionFinale = valeur - 1;

        int ligneFinale = positionFinale / taille;
        int colonneFinale = positionFinale % taille;

        // Distance horizontale et verticale
        distance += abs(ligneActuelle - ligneFinale) + abs(colonneActuelle - colonneFinale);
    }

    return distance;
}


// ==================================================
// VERIFICATION DE SOLVABILITE
// ==================================================

bool SolveurAStar::estSolvable(
    const vector<unsigned char>& grille,
    int taille
) const
{
    int inversions = 0;
    int positionVide = -1;

    for (int i = 0; i < taille * taille; i++)
    {
        if (grille[i] == 0)
        {
            positionVide = i;
            continue;
        }

        for (int j = i + 1; j < taille * taille; j++)
        {
            if (grille[j] != 0 && grille[i] > grille[j])
            {
                inversions++;
            }
        }
    }


    if (taille == 3)
    {
        return (inversions % 2) == 0;
    }
    else if(taille == 4)
    {
        int ligneVideDepuisBas = taille - (positionVide / taille);
        return (inversions + ligneVideDepuisBas) % 2 == 1;
    }
}


// ==================================================
// ALGORITHME A*
// ==================================================

bool SolveurAStar::resoudre(const vector<unsigned char>& grille,int taille)
{
    solution.clear();

    // Vérification de la taille
    if (taille <= 0 || grille.size() != static_cast<size_t>(taille * taille))
    {
        return false;
    }

    // Vérification que chaque valeur est présente une seule fois
    vector<bool> valeursVues(taille * taille, false);

    int positionVide = -1;

    for (int i = 0; i < taille * taille; i++)
    {
        int valeur = grille[i];
        if (valeur >= taille * taille || valeursVues[valeur])
        {
            return false;
        }
        valeursVues[valeur] = true;
        if (valeur == 0)
        {
            positionVide = i;
        }
    }

    // Vérification de la solvabilité
    if (!estSolvable(grille, taille))
    {
        return false;
    }

    // ----------------------------------------------
    // INITIALISATION DES STRUCTURES
    // ----------------------------------------------

    priority_queue<Noeud, vector<Noeud>, Comparateur> ouverts;

    // Meilleur coût connu pour chaque état
    map<vector<unsigned char>, unsigned char> couts;

    // Parent de chaque état
    map<vector<unsigned char>, vector<unsigned char>> parents;

    // Grille de départ
    vector<unsigned char> depart = grille;
    // Grille finale : 1, 2, 3, ..., 0
    vector<unsigned char> arrivee;
    for (int i = 1; i < taille * taille; i++){arrivee.push_back(i);}
    arrivee.push_back(0);

    // Premier noeud
    Noeud premier;

    premier.etat = depart;
    premier.positionVide = positionVide;
    premier.g = 0;
    premier.f = distanceManhattan(depart, taille);

    ouverts.push(premier);

    couts[depart] = 0;


    // ----------------------------------------------
    // BOUCLE PRINCIPALE
    // ----------------------------------------------

    while (!ouverts.empty())
    {
        Noeud courant = ouverts.top();
        ouverts.pop();

        // Ignorer les anciennes entrées de la file
        if (courant.g != couts[courant.etat])
        {
            continue;
        }


        // ------------------------------------------
        // SOLUTION TROUVEE (Condition d'arret)
        // ------------------------------------------

        if (courant.etat == arrivee)
        {
            vector<unsigned char> etatActuel = arrivee;
            vector<int> chemin;

            while (etatActuel != depart)
            {
                auto parent = parents.find(etatActuel);

                if (parent == parents.end())
                {
                    solution.clear();
                    return false;
                }

                auto it = find(
                    etatActuel.begin(),
                    etatActuel.end(),
                    0
                );

                if (it == etatActuel.end())
                {
                    solution.clear();
                    return false;
                }

                chemin.push_back(
                    static_cast<int>(it - etatActuel.begin())
                );

                etatActuel = parent->second;
            }

            solution = chemin;
            return true;
        }


        // ------------------------------------------
        // GENERATION DES VOISINS
        // ------------------------------------------

        int ligne = courant.positionVide / taille;
        int colonne = courant.positionVide % taille;

        const int dx[] = {-1, 1, 0, 0};
        const int dy[] = {0, 0, -1, 1};

        for (int direction = 0; direction < 4; direction++)
        {
            int nouvelleLigne = ligne + dx[direction];
            int nouvelleColonne = colonne + dy[direction];

            // Vérifier les limites
            if (nouvelleLigne < 0 || nouvelleLigne >= taille || nouvelleColonne < 0 || nouvelleColonne >= taille)
            {
                continue;
            }
            int nouvellePosition = nouvelleLigne * taille + nouvelleColonne;

            // Créer le nouvel état
            vector<unsigned char> nouvelEtat = courant.etat;

            swap(nouvelEtat[courant.positionVide],nouvelEtat[nouvellePosition]);

            // Nouveau coût
            int nouveauG = courant.g + 1;

            auto it = couts.find(nouvelEtat);

            // Vérifier si on a trouvé un meilleur chemin
            if (it == couts.end() || nouveauG < it->second)
            {
                couts[nouvelEtat] = nouveauG;

                parents[nouvelEtat] = courant.etat;


                // Calcul de l'heuristique
                int h = distanceManhattan(nouvelEtat, taille);


                // Création du nouveau noeud
                Noeud voisin;

                voisin.etat = nouvelEtat;
                voisin.positionVide = nouvellePosition;
                voisin.g = nouveauG;
                voisin.f = nouveauG + h;

                ouverts.push(voisin);
            }
        }
    }

    // Aucun chemin trouvé
    return false;
}


int SolveurAStar::coupsuivant()
{
    if (solution.empty())
        return -1;

    int res = solution.back();
    solution.pop_back();

    return res;
}
