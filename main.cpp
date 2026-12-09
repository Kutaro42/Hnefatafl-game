/**
 * @file main.cpp
 *
 * @brief Implementation of the Hnefatafl game.
 *
 * This file contains the implementation of the Hnefatafl game, including setup, gameplay, and outcome determination.
 * It also provides a testing suite for various game functions.
 *
 * @author JMB - IUT Informatique La Rochelle
 * @date 10/11/2025
 */

#include <iostream>
#include "typeDef.h"
#include "functions.h"
#include "tests.h"
#include <limits>
#include <algorithm>

using namespace std;


/**
 * @brief Function to play the Hnefatafl game.
 *
 * This function orchestrates the Hnefatafl game, including setup, gameplay, and outcome determination.
 */
void playGame()
{
    // Terminal configuration
    enableTerminalFormatting();
    clearConsole();
    displayHnefataflLogo();

    // Creation of the game structure
    Game game;

    cout << "\n=== BIENVENUE DANS HNEFATAFL ===" << endl;
    cout << "\nConfiguration de la partie...\n" << endl;


    // Board size selection
    BoardSize boardSize;
    bool validChoice = false;

    while (!validChoice) {
        validChoice = chooseSizeBoard(boardSize);
        if (!validChoice) {
            cout << "Veuillez réessayer.\n" << endl;
        }
    }
    // Clean the buffer in case of potential line break
    //cin.clear();
    //cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');


    // Board configuration with chosen size
    game.itsBoard.itsSize = boardSize;
    game.itsBoard.itsCells = nullptr;

    // Board creation
    if (!createBoard(game.itsBoard)) {
        cout << "Erreur fatale lors de la création du plateau." << endl;
        return;
    }

    // Board initialization with pieces
    initializeBoard(game.itsBoard);

    // Player configuration
    cout << "\n=== CONFIGURATION DES JOUEURS ===" << endl;

    // Player 1 - Attacker
    cout << "\nJoueur 1 (Attaquant) - Entrez votre nom : ";
    string nomJoueur1;
    getline(cin, nomJoueur1);

    // Check that the name is not empty
    while (nomJoueur1.empty() || nomJoueur1.find_first_not_of(' ') == string::npos) {
        cout << "Le nom ne peut pas être vide. Réessayez : ";
        getline(cin, nomJoueur1);
    }

    game.itsPlayer1.itsName = nomJoueur1;
    game.itsPlayer1.itsRole = ATTACK;

    // Player 2 - Defender
    cout << "Joueur 2 (Défenseur) - Entrez votre nom : ";
    string nomJoueur2;
    getline(cin, nomJoueur2);

    // Check that the name is not empty
    while (nomJoueur2.empty() || nomJoueur2.find_first_not_of(' ') == string::npos) {
        cout << "Le nom ne peut pas être vide. Réessayez : ";
        getline(cin, nomJoueur2);
    }

    game.itsPlayer2.itsName = nomJoueur2;
    game.itsPlayer2.itsRole = DEFENSE;

    // The defender always starts (Player2)
    game.itsCurrentPlayer = &game.itsPlayer2;

    cout << "\nParfait ! " << game.itsPlayer1.itsName << " (Attaquant) affronte "
         << game.itsPlayer2.itsName << " (Défenseur)" << endl;
    cout << "\nRègles du jeu :" << endl;
    cout << "- Le défenseur joue en premier" << endl;
    cout << "- Format des positions : Lettre + Chiffre (ex: A1, B5)" << endl;
    cout << "- Le roi (☼) doit atteindre une forteresse (coin) pour gagner" << endl;
    cout << "- Les attaquants (◯) doivent capturer le roi" << endl;
    cout << "\nAppuyez sur Entrée pour commencer...";
    cin.clear();
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    // Wait for Enter // Don't forget to include limits

    // Test:
    // bool game_finish =isGameFinished(game);
    // string out =(game_finish)? "fin de partie":"la partie continue";
    // cout<<out;

    // Main game loop
    do {
        clearConsole();
        displayBoard(game.itsBoard);
        /*
        cout << "[DEBUG] switchCurrentPlayer called" << endl;
        cout << "Player1 = " << game.itsPlayer1.itsName << endl;
        cout << "Player2 = " << game.itsPlayer2.itsName << endl;
        cout << "Current = " << game.itsCurrentPlayer->itsName << endl;*/
        // Switch player

        cout << "\n╔═══════════════════════════════════════╗" << endl;
        cout << "║  Tour de " << game.itsCurrentPlayer->itsName;
        // Add spaces for alignment
        //int spaces = 29 - game.itsCurrentPlayer->itsName.length();
        int spaces = max(0, 29 - (int)game.itsCurrentPlayer->itsName.length());

        for (int i = 0; i < spaces; i++) cout << " ";
        cout << "║" << endl;

        if (game.itsCurrentPlayer->itsRole == ATTACK) {
            cout << "║  Rôle : Attaquant (◯)                ║" << endl;
        } else {
            cout << "║  Rôle : Défenseur (◙ et ☼)           ║" << endl;
        }
        cout << "╚═══════════════════════════════════════╝" << endl;

        // Ask the player for their move
        Move move;
        bool moveValid = false;

        while (!moveValid) {
            cout << "\nPosition de départ (ex: A1) : ";
            //cin.ignore(10000, '\n');  // Clean before reading
            if (!getPositionFromInput(move.itsStartPosition, game.itsBoard)) {
                cout << "Position invalide. Réessayez." << endl;
                continue;
            }

            cout << "Position d'arrivée (ex: B1) : ";
            if (!getPositionFromInput(move.itsEndPosition, game.itsBoard)) {
                cout << "Position invalide. Réessayez." << endl;
                continue;
            }

            // Validate the move
            if (!isValidMovement(game, move)) {
                cout << "\n⚠ Mouvement invalide. Veuillez réessayer." << endl;
                //cout<<"BUG ERROR"<<endl;
                cout << "Appuyez sur Entrée pour continuer..."<<endl;

                continue;
            }
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');


            // Redisplay the board so the player can see
            clearConsole();
            displayBoard(game.itsBoard);
            cout << "\nTour de " << game.itsCurrentPlayer->itsName << endl;
            moveValid = true;
        }

        // Execute the move
        movePiece(game, move);

        // Capture enemy pieces
        capturePieces(game, move);
        // Refresh the page to have the visual rendering of the action
        clearConsole();
        displayBoard(game.itsBoard);
        // Small confirmation message
        cout << "\n✓ Mouvement effectué !" << endl;
        cout << "Appuyez sur Entrée pour passer au joueur suivant...";
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        // Switch players
        switchCurrentPlayer(game);

    }while(isGameFinished(game)==false);

    // Final display
    clearConsole();
    displayBoard(game.itsBoard);

    cout << "\n╔═══════════════════════════════════════╗" << endl;
    cout << "║        PARTIE TERMINÉE !              ║" << endl;
    cout << "╚═══════════════════════════════════════╝" << endl;

    // Determine the winner
    const Player* winner = whoWon(game);

    if (winner != nullptr) {
        cout << "\n🎉 FÉLICITATIONS " << winner->itsName << " ! 🎉" << endl;
        cout << "Vous avez remporté la victoire !\n" << endl;

        if (winner->itsRole == DEFENSE) {
            if (isKingEscaped(game.itsBoard)) {
                cout << "→ Le roi s'est échappé vers une forteresse !" << endl;
            } else if (!isSwordLeft(game.itsBoard)) {
                cout << "→ Tous les attaquants ont été éliminés !" << endl;
            }
        } else {
            if (isKingCapturedSimple(game.itsBoard)) {
                cout << "→ Le roi a été capturé !" << endl;
            }
        }
    } else {
        cout << "\n⚖ Match nul - Partie non conclusive." << endl;
    }

    cout << "\nMerci d'avoir joué à Hnefatafl !" << endl;
    cout << "Appuyez sur Entrée pour quitter...";

    cin.clear();
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    // Wait for Enter



    // Memory cleanup
    deleteBoard(game.itsBoard);
}


/**
 * @brief Launches the testing suite.
 *
 * This function runs a suite of tests to validate various game functions.
 */
void launchTests(){
    // Configure terminal for colors and UTF-8 support (important on Windows)
    enableTerminalFormatting();

    // Configure test display settings
    // Set to (true, true) for debug mode with boards and prompts
    // Set to (false, false) for clean test output
    configureTestDisplay(true, true);

    // Display test suite header
    printTestSuiteHeader();

    // ───────────────────────────────────────────────────────────────
    // Step 1: Board Setup and Management Tests
    // ───────────────────────────────────────────────────────────────
    test_chooseSizeBoard();
    test_createBoard();
    //test_deleteBoard();
    test_initializeBoard();

    // ───────────────────────────────────────────────────────────────
    // Step 2: Position and Cell Validation Tests
    // ───────────────────────────────────────────────────────────────
    test_getPositionFromInput();
    /*test_isValidPosition();
    test_isEmptyCell();

    // ───────────────────────────────────────────────────────────────
    // Step 3: Movement and Action Tests
    // ───────────────────────────────────────────────────────────────
    test_isValidMovement();
    test_movePiece();
    test_capturePieces();
    test_switchCurrentPlayer();

    // ───────────────────────────────────────────────────────────────
    // Step 4: Game State and Victory Condition Tests
    // ───────────────────────────────────────────────────────────────
    test_isSwordLeft();
    test_getKingPosition();
    test_isKingEscaped();
    test_isKingCapturedSimple();
    // test_isKingCapturedRecursive();  // Optional: Advanced recursive king capture detection
    test_isGameFinished();
    test_whoWon();*/

    // Display test suite footer
    printTestSuiteFooter();
}

/**
 * @brief Main function of the game.
 *
 * The main function serves as the entry point for the Hnefatafl game.
 * It can be used to start the game or run tests.
 *
 * @return 0 for successful execution.
 */
int main() {


    // Uncomment the line below to run tests
    //launchTests();



    // Start the game
    playGame();

    return 0;
}