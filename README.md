# Poker Universel – Interface Graphique (main_gui.c)

## Description

Ce projet propose une interface graphique en C pour le jeu "Poker Universel", utilisant la bibliothèque SDL2 et SDL2_ttf. L’interface permet de jouer en équipes, de gérer les mains, les paris, et d’afficher les scores de façon interactive.

## Fonctionnalités

- Affichage graphique du plateau, des cartes et des scores
- Gestion des équipes et des joueurs
- Sélection et jeu de cartes à la souris
- Système de paris par joueur
- Affichage dynamique des résultats

## Installation

### Prérequis

- Linux (testé sous Ubuntu)
- [SDL2](https://www.libsdl.org/) et [SDL2_ttf](https://www.libsdl.org/projects/SDL_ttf/)
- Police TrueType (ex : `src/arial.ttf` fournie)

### Installation des dépendances

```sh
sudo apt-get install libsdl2-dev libsdl2-ttf-dev
```

### Compilation

Assurez-vous d’avoir tous les fichiers sources et headers dans les dossiers `src/` et `include/`, puis compilez avec :

```sh
make main_gui
```

Ou manuellement :

```sh
gcc -Wall -Wextra -std=c99 -o bin/main_gui src/main_gui.c obj/board.o obj/player.o obj/card.o obj/interface.o -lSDL2 -lSDL2_ttf
```

## Utilisation

Depuis la racine du projet, lancez :

```sh
./bin/main_gui
```

L’interface s’ouvre dans une fenêtre SDL. Utilisez la souris pour sélectionner les cartes et effectuer les paris.

## Dépendances

- SDL2
- SDL2_ttf
- arial.ttf (ou une autre police TrueType compatible)