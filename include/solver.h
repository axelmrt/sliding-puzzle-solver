#ifndef SOLVEURASTAR_H
#define SOLVEURASTAR_H

#include <vector>
#include <queue>



class SolveurAStar
{
public:
    bool resoudre(const std::vector<unsigned char>& grille,int taille);

    int getNombreCoups() const{return solution.size();}
    int coupsuivant();
private:
    std::vector<int> solution;
    // Structure représentant un état du taquin
    struct Noeud
    {
        std::vector<unsigned char> etat;
        int positionVide;
        int g; // Coût depuis le départ
        int f; // Coût total estimé : g + h
    };
    // Comparateur utilisé par la file de priorité
    struct Comparateur
    {
        bool operator()(const Noeud& a, const Noeud& b) const {return a.f > b.f;}
    };
    int distanceManhattan(const std::vector<unsigned char>& etat,int taille) const;
    bool estSolvable(const std::vector<unsigned char>& grille,int taille) const;
};

#endif
