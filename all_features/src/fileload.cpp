
#include "fileload.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

vector<unsigned char> chargerFichier(const char* file, int& taille)
{
    // Ouverture du fichier
    ifstream fichier(file);

    if (not fichier.is_open())
    {
        throw runtime_error("Impossible d'ouvrir le fichier");
    }

    // Lecture de la taille
    string ligne;

    if (not getline(fichier, ligne))
    {
        throw runtime_error("Fichier vide");
    }

    // Verification que la premiere ligne contient uniquement un entier
    istringstream fluxTaille(ligne);
    string valeur;

    if (not (fluxTaille >> taille) or (fluxTaille >> valeur))
    {
        throw runtime_error("Taille du fichier incorrecte");
    }

    if (taille != 3 and taille != 4)
    {
        throw runtime_error("La taille doit etre 3 ou 4");
    }

    // Preparation de la grille
    vector<unsigned char> grille(taille * taille);
    vector<bool> nombresVus(taille * taille, false);

    int compteur_x = 0;

    // Lecture des lignes de la grille
    for (int i = 0; i < taille; i++)
    {
        if (not getline(fichier, ligne))
        {
            throw runtime_error("Fichier incomplet");
        }

        istringstream flux(ligne);

        for (int j = 0; j < taille; j++)
        {
            if (not (flux >> valeur))
            {
                throw runtime_error("Nombre de cases insuffisant");
            }

            if (valeur == "x")
            {
                grille[i * taille + j] = 0;
                compteur_x++;
            }
            else
            {
                // Verification que la valeur contient uniquement un entier
                istringstream fluxNombre(valeur);
                int nombre;
                char caractere;

                if (not (fluxNombre >> nombre) or
                    (fluxNombre >> caractere))
                {
                    throw runtime_error("Valeur incorrecte dans la grille");
                }

                if (nombre < 1 or nombre >= taille * taille)
                {
                    throw runtime_error("Nombre hors limites");
                }

                if (nombresVus[nombre])
                {
                    throw runtime_error("Nombre en double");
                }

                nombresVus[nombre] = true;
                grille[i * taille + j] = nombre;
            }
        }

        if (flux >> valeur)
        {
            throw runtime_error("Nombre de cases trop important sur une ligne");
        }
    }

    // Verification de la case vide
    if (compteur_x != 1)
    {
        throw runtime_error("Le fichier doit contenir exactement une case vide");
    }

    // Verification des lignes supplementaires
    while (getline(fichier, ligne))
    {
        if (ligne.find_first_not_of(" \t\r") != string::npos)
        {
            throw runtime_error("Lignes supplementaires dans le fichier");
        }
    }

    return grille;
}
