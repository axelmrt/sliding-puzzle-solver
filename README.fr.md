[🇬🇧 English](README.md) | [🇫🇷 Français](README.fr.md)

# Sliding Puzzle Solver 🧩

Jeu de taquin en C++/Qt avec un solveur optimal basé sur l'**algorithme de recherche A\***.

Jouez sur une grille 3 × 3 ou 4 × 4, laissez le solveur jouer les coups optimaux à votre place si vous êtes bloqué, et comparez votre nombre de coups avec le minimum nécessaire.

## 📌 Présentation

Le taquin est une grille carrée composée de tuiles numérotées et d'une case vide. Le but est de faire glisser les tuiles une à une pour les remettre dans l'ordre croissant, de gauche à droite et de haut en bas, avec la case vide en bas à droite.

Deux tailles de grille sont disponibles. On les choisit dans l'interface graphique au début d'une partie :

- **3 × 3** : 8 tuiles et une case vide.
- **4 × 4** : 15 tuiles et une case vide.

## ✨ Fonctionnalités

### 🎮 Jeu
- Choix de la taille de la grille (3 × 3 ou 4 × 4) au début de la partie.
- Mélange par déplacements légaux successifs : la grille générée est toujours soluble.
- Déplacement d'une tuile par un clic, si elle est voisine de la case vide.
- Compteur de coups.
- Détection de la victoire.
- En fin de partie, affichage du nombre de coups du joueur et du **nombre minimal de coups**.

### 🧠 Solveur optimal
- Algorithme A\* basé sur `std::priority_queue`.
- Heuristique de la distance de Manhattan.
- Vérification de la résolubilité avant la recherche.
- Calcul du nombre minimal de coups.
- **Mode aide** : à chaque appui sur le bouton Aide, la solution est recalculée à partir de la grille actuelle et les coups optimaux sont joués automatiquement.

### 📂 Chargement de fichiers
- Chargement d'une grille depuis un fichier texte.
- Exemples de grilles dans le dossier `grille/`.

### 🖥️ Interface graphique (Qt)
- Menu principal : nouvelle partie, chargement d'une grille, quitter.
- Écran de choix de la taille de la grille.
- Plateau de jeu avec tuiles cliquables.
- Bouton d'aide et navigation entre les écrans.

## 🔍 L'algorithme A\*

A\* explore les configurations possibles en développant toujours en priorité celle dont le coût total estimé est le plus faible :

**f(n) = g(n) + h(n)**

- `g(n)` : nombre de déplacements effectués depuis la grille de départ.
- `h(n)` : estimation du nombre de déplacements restants, calculée avec la distance de Manhattan.

La distance de Manhattan est la somme des distances horizontales et verticales entre chaque tuile et sa position finale. La case vide n'est pas comptée. Cette heuristique ne surestime jamais le nombre réel de coups : A\* trouve donc toujours une solution **optimale**.

## 🛠️ Technologies

- **C++17** : logique du jeu et solveur.
- **Qt Widgets** : interface graphique (Qt 5 ou Qt 6).
- **STL** : `std::vector`, `std::priority_queue`.
- **qmake** : système de compilation.
- **Git et GitHub** : gestion de versions.

## 📁 Organisation du projet

```text
sliding-puzzle-solver/
├── JeuTaquin.pro        # fichier de projet qmake
├── mainwindow.ui        # interface Qt Designer
├── include/
│   ├── taquin.h         # modèle de la grille
│   ├── solver.h         # solveur A*
│   ├── fileload.h       # chargement de fichiers
│   └── mainwindow.h     # fenêtre principale
├── src/
│   ├── main.cpp         # point d'entrée
│   ├── taquin.cpp
│   ├── solver.cpp
│   ├── fileload.cpp
│   └── mainwindow.cpp
└── grille/              # exemples de grilles
```

| Composant | Rôle |
|---|---|
| `taquin` | Grille, déplacements légaux, mélange, détection de la victoire |
| `SolveurAStar` | Vérification de la résolubilité, recherche A\*, coup optimal suivant |
| `chargerFichier` | Lecture d'une grille depuis un fichier texte |
| `MainWindow` | Interface Qt, compteur de coups, mode aide, bilan de fin de partie |

Les dossiers `build/` et `bin/` sont créés à la compilation et ne sont pas suivis par Git.

## 🚀 Compilation et exécution

### Prérequis
- Un compilateur compatible C++17.
- Qt 5 ou Qt 6 avec le module Widgets.
- Git.

### Récupérer le projet
```bash
git clone https://github.com/axelmrt/sliding-puzzle-solver.git
cd sliding-puzzle-solver
```

### Compiler et lancer (Linux / macOS)
```bash
qmake JeuTaquin.pro
make
./bin/JeuTaquin
```

### Windows
Ouvrir `JeuTaquin.pro` dans **Qt Creator**, puis cliquer sur **Compiler** et **Exécuter**.
Depuis un terminal Qt MinGW, on peut aussi lancer :
```bash
qmake JeuTaquin.pro
mingw32-make
bin\JeuTaquin.exe
```

## 🔭 Pistes d'amélioration
- Mesurer et afficher le temps de calcul du solveur.
- Utiliser une heuristique plus efficace (conflits linéaires, bases de motifs) pour accélérer les grilles 4 × 4 difficiles.
- Vérifier plus en détail le format des fichiers chargés.
- Ajouter des tests unitaires pour la grille et le solveur.

## 🎓 Objectifs pédagogiques
- Programmation orientée objet en C++.
- Conteneurs de la STL.
- Recherche dans un espace d'états et heuristiques.
- Développement d'une application graphique avec Qt.
- Conception modulaire et gestion de versions avec Git.

## 📚 Références
- [A\* Search : Pieter Abbeel](https://www.youtube.com/watch?v=DhtSZhakyOo)

## 📄 Contexte
Projet pédagogique réalisé dans le cadre d'un cours de développement logiciel en C++.

