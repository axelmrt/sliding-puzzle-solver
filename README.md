[🇬🇧 English](README.md) | [🇫🇷 Français](README.fr.md)

# Sliding Puzzle Solver 🧩

A C++/Qt sliding puzzle (Taquin) game with an optimal solver based on the **A\* search algorithm**.

Play on a 3 × 3 or 4 × 4 board, let the solver play the optimal moves for you when you are stuck, and compare your number of moves with the minimum required.

## 📌 Overview

The sliding puzzle is made of a square grid with numbered tiles and one empty space. The goal is to slide the tiles one at a time until they are in ascending order, from left to right and top to bottom, with the empty space in the bottom-right corner.

Two board sizes are available, chosen from the graphical interface when starting a game:

- **3 × 3**: 8 tiles and one empty space.
- **4 × 4**: 15 tiles and one empty space.

## ✨ Features

### 🎮 Game
- Board size selection (3 × 3 or 4 × 4) at the start of a game.
- Shuffling through successive legal moves, so the generated puzzle is always solvable.
- Move a tile by clicking it, if it is next to the empty space.
- Move counter.
- Victory detection.
- At the end of the game, the player's number of moves is displayed alongside the **minimum number of moves**.

### 🧠 Optimal solver
- A\* search algorithm using `std::priority_queue`.
- Manhattan distance heuristic.
- Solvability check before the search starts.
- Calculation of the minimum number of moves.
- **Help mode**: each time the Help button is pressed, the solution is recalculated from the current board and the optimal moves are played automatically.

### 📂 Loading files
- Load a board from a text file.
- Example boards in the `grille/` folder.

### 🖥️ Graphical interface (Qt)
- Main menu: new game, load a board, quit.
- Board size selection screen.
- Game board with clickable tiles.
- Help button and navigation between screens.

## 🔍 The A\* algorithm

A\* explores the possible board states and always expands the state with the lowest estimated total cost first:

**f(n) = g(n) + h(n)**

- `g(n)`: number of moves made since the starting board.
- `h(n)`: estimated number of remaining moves, using the Manhattan distance.

The Manhattan distance is the sum of the horizontal and vertical distances between each tile and its target position. The empty space is not counted. This heuristic never overestimates the real number of moves, so A\* is guaranteed to find an **optimal** solution.

## 🛠️ Technologies

- **C++17**: game logic and solver.
- **Qt Widgets**: graphical interface (Qt 5 or Qt 6).
- **STL**: `std::vector`, `std::priority_queue`.
- **qmake**: build system.
- **Git and GitHub**: version control.

## 📁 Project structure

```text
sliding-puzzle-solver/
├── JeuTaquin.pro        # qmake project file
├── mainwindow.ui        # Qt Designer interface
├── include/
│   ├── taquin.h         # board model
│   ├── solver.h         # A* solver
│   ├── fileload.h       # file loading
│   └── mainwindow.h     # main window
├── src/
│   ├── main.cpp         # entry point
│   ├── taquin.cpp
│   ├── solver.cpp
│   ├── fileload.cpp
│   └── mainwindow.cpp
└── grille/              # example boards
```

| Component | Role |
|---|---|
| `taquin` | Board, legal moves, shuffling, victory check |
| `SolveurAStar` | Solvability check, A\* search, next optimal move |
| `chargerFichier` | Reads a board from a text file |
| `MainWindow` | Qt interface, move counter, help mode, end-of-game summary |

The `build/` and `bin/` folders are created during compilation and are not tracked by Git.

## 🚀 Getting started

### Prerequisites
- A C++17 compiler.
- Qt 5 or Qt 6 with the Widgets module.
- Git.

### Clone the repository
```bash
git clone https://github.com/axelmrt/sliding-puzzle-solver.git
cd sliding-puzzle-solver
```

### Build and run (Linux / macOS)
```bash
qmake JeuTaquin.pro
make
./bin/JeuTaquin
```

### Windows
Open `JeuTaquin.pro` in **Qt Creator**, then click **Build** and **Run**.
From a Qt MinGW terminal, you can also run:
```bash
qmake JeuTaquin.pro
mingw32-make
bin\JeuTaquin.exe
```

## 🔭 Possible improvements
- Measure and display the time taken by the solver.
- Use a stronger heuristic (linear conflict, pattern databases) to speed up hard 4 × 4 boards.
- Check the format of loaded files more thoroughly.
- Add unit tests for the board model and the solver.

## 🎓 Educational objectives
- Object-oriented programming in C++.
- STL containers.
- State-space search and heuristics.
- Graphical application development with Qt.
- Modular design and version control with Git.

## 📚 References
- [A\* Search: Pieter Abbeel](https://www.youtube.com/watch?v=DhtSZhakyOo)

## 📄 Context
Educational project developed as part of a C++ software development course.

