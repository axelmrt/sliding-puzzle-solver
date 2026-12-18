#ifndef TAQUIN_H
#define TAQUIN_H
#include <iostream>
#include <vector>
class taquin
{
public:
    taquin(int taille, int MixCount);
    taquin(int n, std::vector<unsigned char> valeurs);
    bool deplacerCase(int id_click);
    bool estResolue();
    std::vector<unsigned char> getGrille() const;
private:
    int taille;
    int id_vide;
    int ligne_vide;
    int colonne_vide;
    std::vector<unsigned char> grille;
    std::vector<int> casesValides();
    void melangerGrille(int NbCoups);
};

#endif // TAQUIN_H
