# Hnefatafl : Jeu de Plateau Viking en C++

![Langage](https://img.shields.io/badge/Langage-C%2B%2B17-blue.svg)
![Formation](https://img.shields.io/badge/Formation-BUT1%20Informatique-green.svg)
![Établissement](https://img.shields.io/badge/IUT-La%20Rochelle-orange.svg)
![Plateforme](https://img.shields.io/badge/Plateforme-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey.svg)

Implémentation en console (C++17) du jeu de stratégie viking asymétrique **Hnefatafl**, réalisée dans le cadre de la première année de **BUT Informatique** à l'**IUT de La Rochelle**.

---

## Table des matières

1. [Présentation du projet](#-présentation-du-projet)
2. [Règles du jeu implémentées](#-règles-du-jeu-implémentées)
3. [Architecture et organisation des fichiers](#-architecture-et-organisation-des-fichiers)
4. [Installation et compilation](#-installation-et-compilation)
5. [Utilisation et commandes en jeu](#-utilisation-et-commandes-en-jeu)
6. [Suite de tests unitaires](#-suite-de-tests-unitaires)
7. [Aspects techniques notables](#-aspects-techniques-notables)
8. [Auteurs et crédits](#-auteurs-et-crédits)

---

## Présentation du projet

Le **Hnefatafl** (littéralement *« table du roi »*) est un jeu de société scandinave ancien opposant deux camps aux objectifs et aux effectifs asymétriques :
* **Les Défenseurs (`DEFENSE`)** : protègent le Roi au centre du plateau et tentent de l'escorter jusqu'à l'une des quatre forteresses situées aux angles.
* **Les Attaquants (`ATTACK`)** : encerclent le plateau et cherchent à capturer le Roi avant qu'il ne s'échappe.

Ce projet met en pratique les notions fondamentales du **C++** et de l'algorithmique de première année :
* Allocation dynamique de mémoire à deux dimensions (`Cell**`) et prévention des fuites mémoire.
* Manipulation de structures (`struct`) et d'énumérations fortement typées (`enum`).
* Découpage modulaire (fichiers d'en-tête `.h` et fichiers d'implémentation `.cpp`).
* Validation robuste des entrées utilisateur (`std::cin`, `getline`, vérifications de format et de bornes).
* Exécution d'une batterie de tests unitaires isolés.

---

## Règles du jeu implémentées

### 1. Tailles de plateau disponibles
* **Petit plateau (`LITTLE`  : $11 \times 11$)** : lignes `A` à `K`, colonnes `1` à `11`.
* **Grand plateau (`BIG`  : $13 \times 13$)** : lignes `A` à `M`, colonnes `1` à `13`.

### 2. Pièces et cases spéciales

| Symbole | Élément | Camp / Type | Rôle et restrictions |
| :---: | :--- | :--- | :--- |
| `☼` | **Roi (`KING`)** | Défenseur | Doit atteindre une forteresse d'angle pour gagner. Seule pièce autorisée à entrer dans le château ou les forteresses. |
| `◙` | **Bouclier (`SHIELD`)** | Défenseur (12 pions) | Protège le Roi et capture les attaquants. |
| `◯` | **Épée (`SWORD`)** | Attaquant (24 pions) | Tente d'encercler et de capturer le Roi. |
| `&` | **Château (`CASTLE`)** | Case centrale | Case de départ du Roi. Interdite aux autres pièces (traversée et arrêt impossibles). |
| `X` | **Forteresse (`FORTRESS`)** | 4 coins du plateau | Objectif d'évasion du Roi. Interdite aux autres pièces. |

### 3. Déroulement et déplacements
* **Ordre de jeu** : Le **Défenseur** joue toujours en premier, suivi de l'**Attaquant**.
* **Mouvement** : Toutes les pièces se déplacent uniquement **horizontalement ou verticalement** d'autant de cases libres que souhaité (comme une tour aux échecs). Il est interdit de sauter par-dessus une pièce, le château ou une forteresse.

### 4. Capture et conditions de victoire
* **Capture standard (prise en tenaille)** : Une pièce ennemie (`SWORD` ou `SHIELD`) est capturée et retirée du plateau lorsqu'elle est prise en sandwich orthogonalement entre la pièce qui vient d'être déplacée et une pièce alliée, une forteresse (`X`) ou le château (`&`) (vide pour l'attaquant, vide ou occupé par le Roi pour le défenseur).
* **Victoire des Défenseurs** :
  * Le Roi atteint l'une des 4 forteresses d'angle (`isKingEscaped`).
  * Tous les attaquants ont été éliminés (`!isSwordLeft`).
* **Victoire des Attaquants** :
  * Le Roi est capturé en étant entouré sur ses 4 côtés orthogonaux par des éléments hostiles : épées, bords du plateau, château ou forteresse (`isKingCapturedSimple`).

---

## Architecture et organisation des fichiers

```text
Hnefatafl/
├── typeDef.h        # Définition des types, énumérations (BoardSize, PieceType...) et structures (Board, Game, Move...)
├── functions.h      # Prototypes et documentation Doxygen de toutes les fonctions du moteur de jeu
├── functions.cpp    # Implémentation de l'affichage, du plateau, des mouvements, captures et conditions de fin
├── main.cpp         # Point d'entrée, boucle principale de jeu (playGame) et lanceur de tests (launchTests)
├── tests.h          # Déclarations des fonctions de tests unitaires et constantes de couleurs ANSI
├── tests.cpp        # Suite complète de tests unitaires avec isolation par sous-processus (fork)
└── *.pro            # Fichier de configuration de projet qmake (C++17, application console)
```

---

## Installation et compilation

### Prérequis
* Un compilateur C++ supportant la norme **C++17** (`g++`, `clang++` ou `MSVC`).
* *(Optionnel)* `qmake` et `make` (via Qt Creator ou en ligne de commande).

### Option 1 : Compilation directe avec `g++` (Linux / macOS / MinGW)

```bash
g++ -std=c++17 -Wall -Wextra main.cpp functions.cpp tests.cpp -o Hnefatafl
```

### Option 2 : Compilation avec `qmake` (Projet Qt Console)

```bash
qmake
make
```

> **Note pour Windows :** Le programme utilise `chcp 65001` et `ENABLE_VIRTUAL_TERMINAL_PROCESSING` dans `enableTerminalFormatting()` pour afficher correctement les caractères UTF-8 (`☼`, `◙`, `◯`) et les couleurs ANSI dans l'invite de commandes Windows.

---

## Utilisation et commandes en jeu

1. **Lancer l'exécutable** :
   ```bash
   ./Hnefatafl
   ```
2. **Choisir la taille du plateau** : Saisir `11` (petit plateau) ou `13` (grand plateau).
3. **Saisir les noms des joueurs** :
   * **Joueur 1** : rôle **Attaquant** (`◯`).
   * **Joueur 2** : rôle **Défenseur** (`◙` et `☼`).
4. **Jouer un coup** :
   * Entrer les coordonnées au format **Lettre + Chiffre** (insensible à la casse), par exemple `F4` ou `a1`.
   * Saisir d'abord la **position de départ**, puis la **position d'arrivée**.
   * Le plateau s'actualise automatiquement après chaque mouvement et applique les captures éventuelles.

---

## Suite de tests unitaires

Le projet intègre une suite complète de tests unitaires dans `tests.cpp` couvrant l'ensemble des fonctions du moteur de jeu (`chooseSizeBoard`, `createBoard`, `initializeBoard`, `isValidPosition`, `getPositionFromInput`, `isEmptyCell`, `isValidMovement`, `movePiece`, `capturePieces`, `switchCurrentPlayer`, `isSwordLeft`, `getKingPosition`, `isKingEscaped`, `isKingCapturedSimple`, `isGameFinished`, `whoWon`).

### Activer les tests
Dans `main.cpp`, décommentez l'appel à `launchTests()` dans la fonction `main()` (et activez les fonctions de test souhaitées dans `launchTests()`) :

```cpp
int main() {
    // Décommenter la ligne ci-dessous pour exécuter les tests
    launchTests();

    // Lancer le jeu
    // playGame();
    return 0;
}
```

### Fonctionnalités de la suite de tests
* **Isolation des processus (`fork()` / `waitpid()` sous Linux/macOS/WSL)** : Chaque cas de test s'exécute dans un processus fils dédié. En cas d'erreur de segmentation (`SIGSEGV`) ou de boucle infinie (timeout automatique de 3 secondes), la suite continue son exécution sans s'interrompre.
* **Mode débogage visuel** : `configureTestDisplay(showBoards, showPrompts)` permet d'afficher ou masquer les plateaux et messages pendant l'exécution des tests.

---

## Aspects techniques notables

* **Gestion mémoire dynamique** : Le plateau `Cell** itsCells` est alloué dynamiquement dans `createBoard()` avec nettoyage sécurisé en cas d'échec d'allocation partielle, et libéré proprement via `deleteBoard()`.
* **Validation stricte des saisies** :
  * Rejet des espaces superflus, zéros non significatifs (`011`), caractères invalides et dépassements de capacité.
  * Conversion automatique des coordonnées humaines (`A1`..`M13`) vers des indices tableaux base `0` (`[0][0]`..`[12][12]`).
* **Extension prévue** : Le prototype de `isKingCapturedRecursive()` est prêt dans `functions.h` / `functions.cpp` pour implémenter la détection avancée d'encerclement d'un groupe Défenseur (Roi + Boucliers).

---

## Auteurs et crédits

* **Cadre pédagogique** : Projet SAÉ / TP de **BUT1 Informatique**  : **IUT de La Rochelle** (Année universitaire 2025-2026).
* **Squelette et suite de tests** : Jean Michel Bohe (Enseignant à La Rochelle Université/ IUT filière Informatique).
* **Implémentation du moteur et de la boucle de jeu** : Alexandre Aubin, BUT1.
```