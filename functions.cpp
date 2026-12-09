/**
 * @file fonctions.cpp
 *
 * @brief Implementation of functions for the Hnefatafl game.
 *
 * This file contains the implementation of various functions used in the Hnefatafl game, including
 * board initialization, display, piece movement, capturing, and game state checks.
 *
 * @author JMB - IUT Informatique La Rochelle
 * @date 10/11/2025
 */
#include <windows.h>// était présent à la ligne 19
#include <iostream>
#include "typeDef.h"
#include "functions.h"
#include <string>
#include <cctype>


#ifdef _WIN32

#endif

using namespace std;

// ============================================================================
// SECTION 1: TERMINAL & DISPLAY FUNCTIONS
// ============================================================================

/**
 * @brief Enables terminal formatting support for colors and UTF-8 characters.
 *
 * Configures the terminal to display ANSI color codes and UTF-8 characters.
 * On Windows, activates UTF-8 encoding and ANSI escape sequences.
 * On Linux/macOS, no configuration needed (enabled by default).
 *
 * @return `true` if successful, `false` if an error occurred.
 * @note The game will still work if this fails, but without colors and special characters.
 */
bool enableTerminalFormatting() {
#ifdef _WIN32
    // === STEP 1: Enable UTF-8 output on Windows ===
    // Changes console code page to 65001 (UTF-8)
    // This allows displaying special characters like ⛒ (king), ⏺ (sword), ○ (shield)
    int result = system("chcp 65001 > nul");
    if (result != 0) {
        cerr << "Warning: Failed to set UTF-8 code page (chcp 65001)." << endl;
        // Continue anyway - not critical, game can still run
    }
    
    // === STEP 2: Enable ANSI color codes on Windows 10+ ===
    // This allows using ANSI escape sequences for colored text output
    
    // Get the console output handle
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) {
        cerr << "Error: Failed to get console output handle." << endl;
        cout << "Warning: Terminal formatting could not be enabled." << endl;
        cout << "Colors and special characters may not display correctly." << endl;
        return false;
    }
    
    // Get the current console mode
    DWORD dwMode = 0;
    if (!GetConsoleMode(hOut, &dwMode)) {
        cerr << "Error: Failed to get console mode." << endl;
        cout << "Warning: Terminal formatting could not be enabled." << endl;
        cout << "Colors and special characters may not display correctly." << endl;
        return false;
    }
    
    // Enable virtual terminal processing (ANSI escape sequences)
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    if (!SetConsoleMode(hOut, dwMode)) {
        cerr << "Error: Failed to enable ANSI escape sequences (virtual terminal processing)." << endl;
        cout << "Warning: Terminal formatting could not be enabled." << endl;
        cout << "Colors and special characters may not display correctly." << endl;
        return false;
    }
    
    return true;
#else
    // On Unix-like systems (Linux, macOS), UTF-8 and ANSI codes are usually enabled by default
    return true;
#endif
}

/**
 * @brief Clears the console screen based on the operating system.
 *
 * Executes platform-specific system commands: "cls" on Windows, "clear" on Linux/macOS.
 *
 * @return `true` if successful, `false` if an error occurred.
 * @note If this fails, the game continues but the screen won't be cleared.
 */
bool clearConsole() {
    int result;
#ifdef _WIN32
    result = std::system("cls"); // For Windows
#elif defined(__unix__) || defined(__APPLE__) // Linux or macOS
    result = std::system("clear"); // For Linux and macOS
#else
    // Unsupported operating system
    cerr << "Error: Unsupported operating system for console clearing." << endl;
    cerr << "       Supported systems: Windows, Linux, macOS." << endl;
    return false;
#endif

    // Check if the command executed successfully
    if (result != 0) {
        cerr << "Error: Failed to clear the console screen. Exit code: " << result << endl;
        return false;
    }
    
    return true;
}

/**
 * @brief Displays the game logo in ASCII art.
 *
 * Prints the Hnefatafl game logo with stylized text and credit line.
 * Best called after `clearConsole()` for clean display.
 *
 * @note Uses UTF-8 block characters. Call `enableTerminalFormatting()` first for proper Windows display.
 */
void displayHnefataflLogo() {
    // TODO: Implement logo display

    std::cout << R"(
                     .-'`-.
                    / | |  \
                   /  | |   \
                  |___|_|__  |
                  ||| `|
                  ||   J_   )|
                  `|`-'__`-'|/
                   |  `--'  |
                 .-|        |_
              .-'  \     /  | |`-.
           .-'      `.     /| |   \
          /           ````' | |    \
         |_____             | |     L
      .-' ___   `-.         F F  |  |    ||`-.___
    .'.-'  |  `-.  `.      J J   /  |    ||    _.>
   / /|    |    |`.  \     | |   |/ |    ||_.-'
  / / |    |    |  `. `.   F F   |  |==============================
 J /  |    |    |    \  L J J    |  |      `:::::::.       `:::::::.
 FJ   |    |    |    |L J/ /     |   \       :::::::.        :::::::\
J |() | () | () | () | J L/      |   |        :::::::         :::::::L
| F   | .-'_ \  |    |  LJ       | /  L       ::::::::        :::::::J
| L   | /    \\ |    |  | L      |    |       ::::::::        ::::::::L
| L   ||     ):||    |  | |     /|     L      ::::::::        ::::::::|
J |   ||:._.'::||    |  | |----' |     |      ::::::::        ::::::::|     .---.
J |   |J:::::::||    |  | |    _/\     |      ::::::::        ::::::::|    /(@  o`.
 LJ   | \:::::/ |    |  | |---'\  |    |      ::::::::        ::::::::|   |    /^^^
 J L  |  `-:-'  |    |  | F  | \  |    J      ::::::::        ::::::::|    \ . \vvv
  LJ()| () | () | () |  F F  |  \  \--._L     ::::::::        ::::::::|     \ `--'
  J \ |    |    |    | J J     \    |  |      ::::::::        ::::::::|      \ `.
   \ \|    |    |    | / /    |     |  |      ::::::::        ::::::::|       L  \
    \ \    |    |    |/ /|     |    | .-'|    ::::::::        ::::::::|       |   \
     `.`.  |    |   .'.' |     |    |/ /`L    ::::::::        ::::::::|       |    L
     | `.`-.____|.-'.-'  |     |    | <`. \   ::::::::        ::::::::|       |    |
     | | `-.______.-'    |    \|    |_`::\ `. ::::::::        ::::::::|       F    |
     | J\ |  |           |     |    /:  \::. \::::::::        ::::::::F      /     |
     |  L\|--|           |     _.--|::   `::\ `.::::::       .:::::::J      /      F
     J  J |\\|-.____     |__.-'    |:      \::. \::::        ::::::::F    .'      J
      L  \| >||      `--' J        |'      .`::\ `.:'      .::::::::/   .'        F
      J   |//JJ        |   L       |---.   .--\::. \---.   .---.   <---<         J
       L  |< |J        |\=/|       ( _  \=/  _ `::\ `.  \=/  _  \=/  _  \       /
       J  |\\|J        | | /        )_)  |  (_)  \::. \  |  (_)  |  (_)  |     /
        \ |--|J        |//\\       /    //\     //`::\ `./\     //\     /    .'
         \|  |L `      )/  )` `' '|`---//  `---//  `\::. \ `---//  `---'   .'
VK________|  L_\    '  /___/ ' |  |___//______//_____`::\ |___//_________.'_________
          F  F J``  -'|    | | |  |                    \:_|
          `-'  | ""   |    J `    |           __    __     ____    __     _______     ________      ____     ____________     ____       ________   __    
               |      |     L     |          |  |  |  |   |    \  |  |   |   ____|   |   _____|    /    \   |____    ____|   /    \     |   _____| |  |       
               |      |     \     |          |  |__|  |   |  |  \ |  |   |  |____    |  |___      /  /\  \       |  |       /  /\  \    |  |___    |  |       
               J      |      `.   |          |   __   |   |  |\  \|  |   |   ____|   |   ___|    /  /__\  \      |  |      /  /__\  \   |   ___|   |  |       
                L     F       )`---\         |  |  |  |   |  | \  \  |   |  |____    |  |       /  _____   \     |  |     /   ____   \  |  |       |  |____   
                |    J        /     `.       |__|  |__|   |__|  \____|   |_______|   |__|      /__/      \__\    |__|    /__/      \__\ |__|       |_______|  
                J    J       (        `-.    
                `-.__/       `---.       `.                           _______          ____         _____      _____      _______
                |   J             `.       )                         /  ___  \        /    \       |     \    /     |    |   ____|
                /   |               `-----'                         |  /   \__\      /  /\  \      |  |\  \  /  /|  |    |  |____
               /    F                                               |  |    __      /  /__\  \     |  | \  \/  / |  |    |   ____|
              J    J                                                |  \___|  |    /  _____   \    |  |  \    /  |  |    |  |____
              J    |                                                 \________|   /__/      \__\   |__|   \__/   |__|    |_______|
               `-.-'       N E F A T A F L            G A M E
)" << std::endl;


}

// ============================================================================
// SECTION 2: BOARD MANAGEMENT
// ============================================================================

/**
 * @brief Asks the user to choose the game board size.
 *
 * Prompts the user to select board size: 11 (LITTLE) or 13 (BIG).
 * Validates input strictly (rejects non-integers, invalid sizes, leading zeros, whitespace).
 *
 * @param aBoardSize Reference to store the selected board size (LITTLE or BIG).
 * @return `true` if valid size chosen, `false` otherwise.
 */
bool chooseSizeBoard(BoardSize& aBoardSize){
    // Output variable of type bool:
    bool responseIsGood;

    // Define size variable in "string" mode
    string size;

    // Ask board size LITTLE (1) or BIG (2)
    cout<<"Choisisser une taille de plateau : Petite (11) ou Grande (13) ? > ";
    getline(cin, size);
    if (size.empty()){
        return false;
    }
    cin.clear();

    // -----------------Tests on user input----------------

    // For all characters in the string, if character = a space, then return "false"
    for (char character: size) { 
        if (isspace(static_cast<unsigned char>(character))){
            cout<<"ERROR : le champ de saisie de prend pas en compte les espaces"<<endl;
            return false;
        }
    }
    // For all characters in the string, if they are not translatable to a digit, return "false"
    for (char character : size) {
        if (!isdigit(static_cast<unsigned char>(character))) {
            cout<<"ERROR : Le champ de saisie prend en compte uniquement les chiffres (11  ou 13)"<<endl;
            return false;
        }
    } 
    // If the size of size exceeds 1 and the first digit is a zero, return "false"
    if (size.size() > 1 && size[0] == '0') {
        cout<<"ERROR : Pas de zéros superficiels, entrez simplement les nombres 11, ou 13 !"<<endl;
        
        return false;
    }
    
    
    // Convert the string size to a numeric integer size_integerValue for comparison with LITTLE and BIG using the stoi() function (= STring On Integer)
    int size_integerValue = stoi(size);

    // Compare with enum types LITTLE and BIG

    if (size_integerValue != LITTLE && size_integerValue !=BIG){
        cout<<"ERROR : veuiller choisir une taille valide (11 ou 13)"<<endl;
        responseIsGood =false;
    }
    else {
        // If we choose LITTLE, aBoardsize=LITTLE, else it choose BIG.
        aBoardSize = (size_integerValue==LITTLE)? LITTLE:BIG;
        responseIsGood = true;
    }    
    
    // The operator responseIsGood returns true if the integer is valid, and false otherwise.
    return responseIsGood;
}


/**
 * @brief Dynamically creates a game board.
 *
 * Allocates memory for a 2D array of cells. Validates board size and checks for existing allocation.
 * Cleans up memory on failure to avoid leaks.
 *
 * @param aBoard Reference to the Board object (`itsSize` must be set).
 * @return `true` if successful, `false` on allocation failure or invalid input.
 */

bool createBoard(Board& aBoard){
    int size = aBoard.itsSize;
    
    // Size validation
    if (size <= 0) {
        return false;
    }
    
    // Check if the array is already allocated (prevent double allocation)
    if (aBoard.itsCells != nullptr) {
        return false;
    }

    // Allocation of the pointer array
    aBoard.itsCells = new (nothrow) Cell*[size];
    if (aBoard.itsCells == nullptr) {
        cout << "Erreur lors de la création du tableau !" << endl;
        return false;
    }
    
    // Initialize all pointers to nullptr first
    for (int i = 0; i < size; i++) {
        aBoard.itsCells[i] = nullptr;
    }
    
    // Allocation of each row
    for (int i = 0; i < size; i++) {
        aBoard.itsCells[i] = new (nothrow) Cell[size];
        if (aBoard.itsCells[i] == nullptr) {
            // Cleanup in case of failure
            for (int k = 0; k < i; k++) {
                delete[] aBoard.itsCells[k];
            }
            delete[] aBoard.itsCells;
            aBoard.itsCells = nullptr;
            cout << "Erreur lors de la création du tableau !" << endl;
            return false;
        }
        
        // Initialize each cell in the row
        for (int j = 0; j < size; j++) {
            aBoard.itsCells[i][j].itsCellType = NORMAL;
            aBoard.itsCells[i][j].itsPieceType = NONE;
        }
    }

    return true;
}
/**
 * @brief Frees the memory allocated for the game board.
 *
 * Deallocates the 2D array of cells and sets `itsCells` to `nullptr`.
 * Safe to call multiple times (does nothing if already freed).
 *
 * @param aBoard Reference to the Board object to deallocate.
 */
void deleteBoard(Board& aBoard) {
    // TODO: Implement board deallocation
    // If the cell pointer points to nothing, then finish the function
    if (aBoard.itsCells != nullptr) {

        // For all pointed cells, deallocate the memory.
        for (int i = 0; i < aBoard.itsSize; i++) {
            delete[] aBoard.itsCells[i];
        }

        // Destroy the remaining structure

        delete[] aBoard.itsCells;

        // Initialize the "read head" pointer to void to prevent it from pointing anywhere
        aBoard.itsCells = nullptr;
    }

}
/**
 * @brief Displays the game board with piece positions and labels.
 *
 * Shows the board with column numbers (1-N) and row letters (A-N).
 * Displays pieces (shields, swords, king) and special cells (castle, fortresses).
 *
 * @param aBoard The game board object to display.
 * @note Handles both LITTLE (11x11) and BIG (13x13) board sizes.
 */
void displayBoard(const Board& aBoard) {
    // Work directly on aBoard
    // Do NOT call createBoard() here
    string spaceToShow;
    
    if (aBoard.itsCells == nullptr) {
        cout << "Erreur : tableau non alloué !" << endl;
        return;
    }

    // Display column numbers (1 to N)
    cout<<"  ";
    for (int nbr = 1; nbr <= aBoard.itsSize; nbr++) {  // Fixed: <= instead of <
        // Reduce and adapt the space between digits/numbers according to graphic size
        spaceToShow =(nbr<10)? "   ":"  ";
        cout << spaceToShow<< nbr ; // Display each number
    }
    cout << endl <<"   ";
    // Draw the separator line between each row of cells
    for (int i=0;i<aBoard.itsSize;i++){
        cout<<"+---";
    }
    cout<<"+"<<endl;

    // Define the piece to display
    string pieceToShow;
    string typeCaseToShow;

    // Display the array with row letters
    char colm = 'A';
    for (int i = 0; i < aBoard.itsSize; i++) {
        cout << colm << "  ";
        colm++;
        

        /*for (int j = 0; j < aBoard.itsSize; j++) {
            if(aBoard.itsCells[i][j].itsPieceType == NONE){
                if(aBoard.itsCells[i][j].itsCellType ==CASTLE){
                    typeCaseToShow = " ";
                    cout << "| " <<typeCaseToShow<<" " ;
                }
                else if (aBoard.itsCells[i][j].itsCellType == FORTRESS){
                    typeCaseToShow = "X";
                    cout << "| " << typeCaseToShow <<" ";
                }
                else{
                    typeCaseToShow = " ";
                    cout << "| " <<typeCaseToShow<<" " ;
                }
            }
            else{
                if(aBoard.itsCells[i][j].itsCellType == NORMAL){
                    // If it's 2, display a black pawn, if it's 1 display a white pawn
                    pieceToShow = (aBoard.itsCells[i][j].itsPieceType==2)?"◯":(aBoard.itsCells[i][j].itsPieceType==1)? "◙":(aBoard.itsCells[i][j].itsPieceType==KING)? "☼":"&";;;//◘
                    cout << "| " << pieceToShow<<" " ;
                }

            }*/
        for (int j = 0; j < aBoard.itsSize; j++) {
            // First check if there is a piece to display (pieces have priority)
            if(aBoard.itsCells[i][j].itsPieceType != NONE){
                // Display the piece according to its type
                pieceToShow = (aBoard.itsCells[i][j].itsPieceType==KING)?"☼":
                                  (aBoard.itsCells[i][j].itsPieceType==SHIELD)?"◙":
                                  (aBoard.itsCells[i][j].itsPieceType==SWORD)?"◯":" ";
                cout << "| " << pieceToShow<<" " ;
            }
            // If no piece, display the cell type
            else if (aBoard.itsCells[i][j].itsCellType == FORTRESS){
                typeCaseToShow = "X";
                cout << "| " << typeCaseToShow <<" ";
            }
            else if (aBoard.itsCells[i][j].itsCellType == CASTLE){
                typeCaseToShow = "&";
                cout << "| " << typeCaseToShow <<" ";
            }
            else {
                // Empty normal cell
                cout << "|   ";
            }
        }

        cout <<"|"<< endl << "   ";
        // Draw the line according to the array size
        for (int i=0;i<aBoard.itsSize;i++){
        cout<<"+---";
        }
        cout<<"+"<<endl;


    }
}

/**
 * @brief Initializes the game board with starting positions.
 *
 * Places fortresses (4 corners), castle (center), king (center),
 * shields (12 defenders), and swords (24 attackers) based on board size.
 *
 * @param aBoard The board object to initialize (`itsCells` must be allocated, `itsSize` must be set).
 * @note Adjusts piece positions for LITTLE (11x11) vs BIG (13x13) boards.
 */
void initializeBoard(Board& aBoard)
{
    // Work directly on aBoard (no copy)
    // Do NOT call createBoard() here
    
    if (aBoard.itsCells == nullptr) {
        cout << "Erreur : tableau non alloué !" << endl;
        return;
    }
    


    
    // Place the king, the fortresses, etc . . .
    //--------------------------------------------------------------------------------
    //                                  If array = 11:
    //--------------------------------------------------------------------------------

    if (aBoard.itsSize==LITTLE){
        // Place the fortresses
        aBoard.itsCells[0][0].itsCellType  =FORTRESS;
        aBoard.itsCells[10][0].itsCellType =FORTRESS;
        aBoard.itsCells[0][10].itsCellType =FORTRESS;
        aBoard.itsCells[10][10].itsCellType =FORTRESS;


        // PLACE THE PAWNS:

        // 1) PLACE THE KING
        aBoard.itsCells[5][5].itsPieceType = KING;
        // Place the central castle
        aBoard.itsCells[5][5].itsCellType = CASTLE;  // For LITTLE

        // 2) PLACE THE ATTACKERS

        // Outer lines:
        for (int i=3;i<=7;i++){
            // Top line
            aBoard.itsCells[i][0].itsPieceType = SWORD;
            // Left column
            aBoard.itsCells[0][i].itsPieceType = SWORD;
            // Bottom line
            aBoard.itsCells[10][i].itsPieceType = SWORD;
            // Right column
            aBoard.itsCells[i][10].itsPieceType = SWORD;
        }
        // Place the remaining pawns on the inner lines:

        // Top line
        aBoard.itsCells[5][1].itsPieceType = SWORD;

        // Left column
        aBoard.itsCells[1][5].itsPieceType = SWORD;

        // Right line
        aBoard.itsCells[9][5].itsPieceType = SWORD;

        // Bottom line
        aBoard.itsCells[5][9].itsPieceType = SWORD;


        // PLACE THE DEFENDERS

        // Right and left lateral columns
        for (int i=4;i<=6;i++){
            aBoard.itsCells[4][i].itsPieceType = SHIELD;
            aBoard.itsCells[6][i].itsPieceType = SHIELD;

        }
        // Central column
        for (int i=3;i<=7;i++){
            if (i==5){
                i++;
            }
            aBoard.itsCells[5][i].itsPieceType = SHIELD;

        }
        // Outer lateral infantrymen
        aBoard.itsCells[3][5].itsPieceType = SHIELD;
        aBoard.itsCells[7][5].itsPieceType = SHIELD;



    }
    //------------------------------------------------------------------------------
    //                              IF the array = 13:
    //------------------------------------------------------------------------------

    if(aBoard.itsSize==BIG){
        
        // PLACE THE PAWNS -->(LITTLE.size+1 for BIG):

        // 1) PLACE THE KING
        // Place the central castle:
        aBoard.itsCells[6][6].itsCellType = CASTLE;  // For BIG
        aBoard.itsCells[6][6].itsPieceType = KING;

        // 2) PLACE THE ATTACKERS

        // Outer lines:
        for (int i=4;i<=8;i++){
            // Top line
            aBoard.itsCells[i][0].itsPieceType = SWORD;
            // Left column
            aBoard.itsCells[0][i].itsPieceType = SWORD;
            // Bottom line
            aBoard.itsCells[12][i].itsPieceType = SWORD;
            // Right column
            aBoard.itsCells[i][12].itsPieceType = SWORD;
        }
        // Place the remaining pawns on the inner lines:

        // Left line
        aBoard.itsCells[6][1].itsPieceType = SWORD;

        // Top column
        aBoard.itsCells[1][6].itsPieceType = SWORD;

        // Bottom line
        aBoard.itsCells[11][6].itsPieceType = SWORD;

        // Right line
        aBoard.itsCells[6][11].itsPieceType = SWORD;

        // PLACE THE DEFENDERS:
        // 3-9 without the 6

        // Central cross:

        // 1)-horizontal line:
        for (int i=3;i<=9;i++){
            if (i==6){
                i++;
            }
            aBoard.itsCells[6][i].itsPieceType = SHIELD;

        }
        // 2)-vertical line:
        for (int i=3;i<=9;i++){
            if (i==6){
                i++;
            }
            aBoard.itsCells[i][6].itsPieceType = SHIELD;

        }

    }






    

}



// ============================================================================
// SECTION 3: POSITION MANAGEMENT
// ============================================================================

/**
 * @brief Checks if a position is valid within the game board.
 *
 * Verifies that row and column indices are within board bounds (0-based indexing).
 *
 * @param aPos The position to check (row and column indices).
 * @param aBoard The game board containing size information.
 * @return `true` if position is within bounds, `false` otherwise.
 */
bool isValidPosition(const Position& aPos, const Board& aBoard) {
    // TODO: Implement position validation

    // Output variable
    bool output;

    //-------------------------------------------------------------------------------
    // In the case where the array = 11:
    //-------------------------------------------------------------------------------
    if(aBoard.itsSize==LITTLE){
        // Is the position below the 11th cell of the row?
        if (aPos.itsCol<11 && aPos.itsRow<11){
            // Is the position below the 11th cell of the column?
            if(aPos.itsCol>=0 && aPos.itsRow>=0){

                // The position is valid because it verifies both conditions
                output = true;
            }
            else {
                // The position only verifies one case
                output = false;
            }
        }
        else {
            // The position verifies none of the cases
            output = false;

        }
    }
     //-------------------------------------------------------------------------------
    // In the case where the array = 13:
    //-------------------------------------------------------------------------------
    if(aBoard.itsSize==BIG){
        // Is the position below the 13th cell of the row and below the 13th cell of the column?
        if (aPos.itsCol<13 && aPos.itsRow<13){
            // Is the position above the first cell of the column and the row?
            if(aPos.itsCol>=0 && aPos.itsRow>=0){

                // The position is valid because it verifies both conditions
                output = true;
            }
            else {
                // The position only verifies one case
                output = false;
            }
        }
        else {
            // The position verifies none of the cases
            output = false;

        }
    }

    return output;
    
}


/**
 * @brief Retrieves and validates a position from user input (format: letter + number).
 *
 * Expects format: letter (A-Z) + number (1-based, e.g., "A1", "C3").
 * Validates: letter format, numeric digits, overflow protection, board bounds.
 * Updates `aPosition` with 0-based indices if valid.
 *
 * @param aPosition Reference to Position structure to update with user input.
 * @param aBoard The game board for bounds validation.
 * @return `true` if input valid and position updated, `false` otherwise.
 */
bool getPositionFromInput(Position& aPosition, const Board& aBoard)
{
    // TODO: Implement reading/validation
    string entry;
    cin>>entry;


    bool output=true;
    char firstchar=entry[0];
    int nb1=(int)firstchar;
    int numberchar;
    // Empty test security
    if(entry.empty()) return false;



    // Check that the string is not empty
    if (entry.empty()) {
        cout << "ERREUR : Position vide" << endl;
        output = false;
    }

    // We verify the second entry:
    // Extract the numeric part
    // substr(1) takes everything from index 1 to the end
    
    // We take care of converting the int to adapt it to the C++ array system (=first cell = cell 0)
    string numeroStr = entry.substr(1);
    
    // Check that the numeric part is not empty
    if (numeroStr.empty()) {
        // cout << "ERREUR : Il manque le numéro de colonne" << endl;
        output= false;
    }
    
    // Check that all characters are digits
    for (char c : numeroStr) {
        if (!isdigit(c)) {
            // cout << "ERREUR : La partie numérique contient des caractères invalides" << endl;
            output =false;
        }
        else {
            numberchar = stoi(numeroStr);
        }
    }

    // Verify the first entry characters:
    
    // We use the functions provided in cctype for verifications |-->(65-90) for uppercase alpha
    if (isalpha(firstchar)){
        // We subtract 65 from uppercase alpha to obtain an exploitable integer for position calculation
        if(isupper(firstchar)){
            nb1-=65;// nb1=nb1-65
        }
        // We subtract 97 from lowercase characters to obtain an exploitable integer for position calculation
        else{
            nb1-=97;

        }

    }
    // Otherwise, return false
    else{
        output= false;
    }

    // Security for out of array:
    

//------------------------------------------------------------------------------------------
//                              ASSIGN THE INPUT DATA TO Position
//------------------------------------------------------------------------------------------

    if(output==true){
        aPosition.itsCol=numberchar-1; // We subtract 1 so that the data is exploitable by the array
        aPosition.itsRow=nb1;
        output=isValidPosition(aPosition, aBoard);
        if (output==true){
            // Verifications:
            cout<<" Rangée : "<<(aPosition.itsRow + 1)<<"colonne : "<<(aPosition.itsCol+1)<<endl;
        }
        else{
            cout<<"Erreur : position invalide !"<<endl;
        }

        
    }
    else{
        cout<<"Erreur : position invalide !"<<endl;
    }



    return output;
}


/**
 * @brief Checks if a cell is empty (contains no piece).
 *
 * A cell is empty if `itsPieceType` is NONE (ignores `itsCellType`).
 *
 * @param aBoard The game board.
 * @param aPos The position of the cell to check.
 * @return `true` if cell is empty, `false` if it contains a piece.
 */
bool isEmptyCell(const Board& aBoard, const Position& aPos) {
    // TODO: Implement verification

    // Initialize variables:
    // Output variable
    bool output=true;
    int row =aPos.itsRow;
    int col = aPos.itsCol;

    // Position verification
    if (aBoard.itsCells[row][col].itsPieceType==NONE){
        // Output stays true (by security we add it anyway)
        output=true;
    }
    else {
        // Output becomes false
        output=false;
    }

    return output;
}

// ============================================================================
// SECTION 4: MOVEMENT & ACTIONS
// ============================================================================

/**
 * @brief Checks if a move is valid for the current player.
 *
 * Validates: piece ownership (SWORD for ATTACK, SHIELD/KING for DEFENSE),
 * horizontal/vertical movement only, clear path (no pieces blocking),
 * special cell restrictions (only KING can finish on FORTRESS/CASTLE).
 *
 * @param aGame Current game state (player, board).
 * @param aMove The move to validate (start and end positions).
 * @return `true` if move is valid, `false` otherwise.
 */
bool isValidMovement(const Game& aGame, const Move& aMove)
{
    // TODO: Implement validation
    // Output variable:
    bool output=true;

    // Verify that the movement is includable in the grid
    // Starting position
    int dcol =aMove.itsStartPosition.itsCol;
    int drow =aMove.itsStartPosition.itsRow;

    int ecol =aMove.itsEndPosition.itsCol;
    int erow =aMove.itsEndPosition.itsRow;
    //-----------------------------------------------------------------------------------------------
    //                                    1)  OCCUPATION FOR THE STARTING CELL:
    //-----------------------------------------------------------------------------------------------
    // Verify that there is a piece at this location
    if(output==true){
        if(aGame.itsBoard.itsCells[drow][dcol].itsPieceType==NONE){
            output=false;
            cout<<"ERROR : Aucune pièce à déplacer à cette position !"<<endl;
        }
    }

    
    
    // Verify who is playing:
    // If it's the attacking player:
    if (aGame.itsCurrentPlayer->itsRole == ATTACK){

        // The function will return true if the piece belongs to him, otherwise, false
        if(aGame.itsBoard.itsCells[drow][dcol].itsPieceType==SWORD){
            output=true;
        }
        else{
            output=false;
            cout<<"case de départ non valide ! (cette pièce ne vous appartient pas !)"<<endl;
        }

    }
    // If it's the defending player:
    else if (aGame.itsCurrentPlayer->itsRole == DEFENSE){
        // The function will return true if the piece belongs to him, otherwise, false
        if(aGame.itsBoard.itsCells[drow][dcol].itsPieceType==SHIELD || aGame.itsBoard.itsCells[drow][dcol].itsPieceType==KING){
            output=true;
        }
        else{
            output=false;
            cout<<"case de départ non valide ! (cette pièce ne vous appartient pas !)"<<endl;
        }

    }
    else {
        cout<<"ERROR : le joueur actuel est indéfinit !"<<endl;
        output=false;
    }

    

    //--------------------------------------------------------------------------------------------------
    //                          2) OCCUPATION FOR THE DESTINATION CELL
    //--------------------------------------------------------------------------------------------------

        
    if (output==true){
        // SPECIAL CASE FOR FORTRESS AND CASTLE CELLS
        if(aGame.itsBoard.itsCells[erow][ecol].itsCellType==CASTLE || aGame.itsBoard.itsCells[erow][ecol].itsCellType==FORTRESS){
            // If the piece is a king, he has the right to go on this cell, otherwise, the function returns false
            if (aGame.itsBoard.itsCells[drow][dcol].itsPieceType==KING){

                output=true;
            }
            else {
                output=false;
                cout<<"ERROR : Seul le roi peut entrer dans une case Chateau ou une case Forteresse"<<endl;
            }
        }
        // The function will return true if the cell is empty, otherwise, false
        if(aGame.itsBoard.itsCells[erow][ecol].itsPieceType==NONE){
            output=true;
        }
        else{
            output=false;
            cout<<"ERROR : cette case est déjà occupée par une pièce ! "<<endl;
        }

    }
    //--------------------------------------------------------------------------------------------------
    //                          3) FOR PAWN MOVEMENT
    //--------------------------------------------------------------------------------------------------
    if(output==true){
        // We verify that the destination cell is included in the same row or column as the starting cell
        if (ecol==dcol || erow==drow){
            output=true; // In this case the movement is valid (we add output=true by security, but it's useless here)
            // We consider for now here that the player can play a move whose destination cell is equal to the starting cell
            //**************
        }
        else {
            // If the cell doesn't respect the movement rules, the function will return false
            output=false;

        }

    }

    //--------------------------------------------------------------------------------------------------
    //                          5) PASSING OVER PIECES
    //--------------------------------------------------------------------------------------------------
    /*
    // Calculate the path that separates a pawn from its destination:
    if(output==true){
        // If the destination is on the same column:
        if(dcol==ecol){
            if(drow<erow){ // Sweep from right to left
                for(int i=drow;i<erow;i++){
                    if(aGame.itsBoard.itsCells[i][dcol].itsPieceType==NONE){
                        output=true;
                    }
                    else{
                        output=false;
                        cout<<"ERROR : Position invalide !"<<endl;
                    }

                }
            }
            else if(drow>erow){// Sweep from left to right
                for(int i=drow;i<erow;i--){
                    if(aGame.itsBoard.itsCells[i][dcol].itsPieceType==NONE){
                        output=true;
                    }
                    else{
                        output=false;
                        cout<<"ERROR : Position invalide !"<<endl;
                    }
                }

            }
        }
        else if(drow==erow){
            // Code here
            if(dcol<ecol){ // Sweep from top to bottom
                for(int i=dcol;i<ecol;i++){
                    if(aGame.itsBoard.itsCells[drow][i].itsPieceType==NONE){
                        output=true;
                    }
                    else{
                        output=false;
                        cout<<"ERROR : Position invalide !"<<endl;
                    }
                }
            }
            else if(dcol>ecol){// Sweep from bottom to top
                for(int i=drow;i<erow;i--){
                    if(aGame.itsBoard.itsCells[drow][i].itsPieceType==NONE){
                        output=true;
                    }
                    else{
                        output=false;
                        cout<<"ERROR : Position invalide !"<<endl;
                    }
                }

            }

        }
        else{
            cout<<"Un problème est survenu lors du calcul de trajectoire, la osition n'est pas valide !"<<endl;

        }
    }
    */
    //--------------------------------------------------------------------------------------------------
    //                          5) PASSING OVER PIECES
    //--------------------------------------------------------------------------------------------------

    if(output==true){
        // Verify that this is not a move in place
        if(dcol==ecol && drow==erow){
            output=false;
            cout<<"ERROR : Déplacement sur place non autorisé !"<<endl;
        }
        // If the destination is on the same column:
        else if(dcol==ecol){
            if(drow<erow){ // Move upward
                for(int i=drow+1; i<erow && output==true; i++){
                    if(aGame.itsBoard.itsCells[i][dcol].itsPieceType!=NONE){
                        output=false;
                        cout<<"ERROR : Une pièce bloque le chemin !"<<endl;
                    }
                }
            }
            else if(drow>erow){ // Move downward
                for(int i=drow-1; i>erow && output==true; i--){
                    if(aGame.itsBoard.itsCells[i][dcol].itsPieceType!=NONE){
                        output=false;
                        cout<<"ERROR : Une pièce bloque le chemin !"<<endl;
                    }
                }
            }
        }
        // If the destination is on the same row:
        else if(drow==erow){
            if(dcol<ecol){ // Move to the right
                for(int i=dcol+1; i<ecol && output==true; i++){
                    if(aGame.itsBoard.itsCells[drow][i].itsPieceType!=NONE){
                        output=false;
                        cout<<"ERROR : Une pièce bloque le chemin !"<<endl;
                    }
                }
            }
            else if(dcol>ecol){ // Move to the left
                for(int i=dcol-1; i>ecol && output==true; i--){
                    if(aGame.itsBoard.itsCells[drow][i].itsPieceType!=NONE){
                        output=false;
                        cout<<"ERROR : Une pièce bloque le chemin !"<<endl;
                    }
                }
            }
        }
    }


    return output;
}


/**
 * @brief Moves a piece on the board.
 *
 * Transfers piece from start position to end position. Clears start cell (sets to NONE).
 * Cell types (NORMAL, FORTRESS, CASTLE) remain unchanged.
 *
 * @param aGame Current game state.
 * @param aMove The move to execute (start and end positions).
 * @note Assumes move is valid. Use `isValidMovement()` first to validate.
 */
void movePiece(Game& aGame, const Move& aMove) {
    // TODO: Implement movement

    // Retrieve starting and destination coordinates in usual variables for practicality reasons
    int drow=aMove.itsStartPosition.itsRow;
    int dcol=aMove.itsStartPosition.itsCol;
    int erow=aMove.itsEndPosition.itsRow;
    int ecol=aMove.itsEndPosition.itsCol;
    
    
    // Retrieve the piece to make a copy:
    PieceType PiecetoMove = aGame.itsBoard.itsCells[drow][dcol].itsPieceType;
    // Delete the original piece:
    aGame.itsBoard.itsCells[drow][dcol].itsPieceType=NONE;

    // Place the copy on the destination cell
    aGame.itsBoard.itsCells[erow][ecol].itsPieceType=PiecetoMove;
    
}

/**
 * @brief Removes captured pieces from the board.
 *
 * Checks all 4 cardinal directions from move end position. Applies capture rules:
 * - ATTACK captures SHIELD when sandwiched between SWORD/FORTRESS/empty CASTLE
 * - DEFENSE captures SWORD when sandwiched between SHIELD/KING/FORTRESS/CASTLE
 *
 * @param aGame Current game state.
 * @param aMove The executed move (uses end position for capture check).
 * @note Assumes move already validated and executed. Modifies board to remove captured pieces.
 */
void capturePieces(Game& aGame, const Move& aMove) {
    // TODO: Implement capture
    int ecol=aMove.itsEndPosition.itsCol;
    int erow=aMove.itsEndPosition.itsRow;
    //-------------------------------------------------------------------------------------------------
    //                             Scan the surroundings of the destination position
    //-------------------------------------------------------------------------------------------------

    // Who is the current player? Store in the piece variable:
    int piece=aGame.itsBoard.itsCells[erow][ecol].itsPieceType;
    

    
    /*
    aGame.itsBoard.itsCells[erow+1][ecol].itsPieceType==NONE --> above
    aGame.itsBoard.itsCells[erow-1][ecol].itsPieceType==NONE --> below
    aGame.itsBoard.itsCells[erow][ecol+1].itsPieceType==NONE --> to the right
    aGame.itsBoard.itsCells[erow+1][ecol-1].itsPieceType==NONE --> to the left
    */
    
    // Search for adjacent pieces:
    // 1 cell above
    Position top_case;

    top_case.itsRow=erow+1;
    top_case.itsCol=ecol;
    
    // 2 cells above
    Position top_case_up;

    top_case_up.itsRow=erow+2;
    top_case_up.itsCol=ecol;

    // Cell below
    Position bot_case; 

    bot_case.itsRow=erow-1;
    bot_case.itsCol=ecol;

    // 2 cells below
    Position bot_case_down;

    bot_case_down.itsRow=erow-2;
    bot_case_down.itsCol=ecol;

    // Cell to the right
    Position right_case;

    right_case.itsRow=erow;
    right_case.itsCol=ecol+1;

    // 2 cells to the right
    Position right_case_right;

    right_case_right.itsRow=erow;
    right_case_right.itsCol=ecol+2;

    // Cell to the left
    Position left_case;

    left_case.itsRow=erow;
    left_case.itsCol=ecol-1;

    // 2 cells to the left
    Position left_case_left;

    left_case_left.itsRow=erow;
    left_case_left.itsCol=ecol-2;

    //-----------------------------------------------------------------------------------------
    //         Verify if adjacent pieces are capturable, if yes, capture them!
    //-----------------------------------------------------------------------------------------

    // Verify above:
    // Does the cell exist?
    if (isValidPosition(top_case, aGame.itsBoard)){
        // If yes:
        // Does the cell after exist?
        if(isValidPosition(top_case_up,aGame.itsBoard)){
            // If yes:
            // For the attacker:
            // Prepare the capture: if piece played = SWORD and next cell =SHIELD and cell after that = sword or fortress or empty castle
            if(piece==SWORD && (aGame.itsBoard.itsCells[top_case.itsRow][top_case.itsCol].itsPieceType==SHIELD) && (aGame.itsBoard.itsCells[top_case_up.itsRow][top_case_up.itsCol].itsCellType==FORTRESS||(aGame.itsBoard.itsCells[top_case_up.itsRow][top_case_up.itsCol].itsCellType==CASTLE && aGame.itsBoard.itsCells[top_case_up.itsRow][top_case_up.itsCol].itsPieceType==NONE)||aGame.itsBoard.itsCells[top_case_up.itsRow][top_case_up.itsCol].itsPieceType==SWORD)){
                // Delete the captured piece:
                aGame.itsBoard.itsCells[top_case.itsRow][top_case.itsCol].itsPieceType=NONE;

            }
            // For the defender:
            // Prepare the capture: if piece played =SHIELD or KING and next cell =SWORD, and cell after that =SHIELD or KING or Fortress or castle (filled or empty)
            else if((piece==SHIELD ||piece==KING) && (aGame.itsBoard.itsCells[top_case.itsRow][top_case.itsCol].itsPieceType==SWORD) && (aGame.itsBoard.itsCells[top_case_up.itsRow][top_case_up.itsCol].itsPieceType==SHIELD ||aGame.itsBoard.itsCells[top_case_up.itsRow][top_case_up.itsCol].itsPieceType==KING||aGame.itsBoard.itsCells[top_case_up.itsRow][top_case_up.itsCol].itsCellType==FORTRESS ||(aGame.itsBoard.itsCells[top_case_up.itsRow][top_case_up.itsCol].itsCellType==CASTLE))){
                // Delete the captured piece:
                aGame.itsBoard.itsCells[top_case.itsRow][top_case.itsCol].itsPieceType=NONE;
            }
        }
    }
    // Verify below
    // Does the cell exist?
    if (isValidPosition(bot_case, aGame.itsBoard)){
        // If yes:
        // Does the cell after exist?
        if(isValidPosition(bot_case_down,aGame.itsBoard)){
            // If yes:
            // For the attacker:
            // Prepare the capture: if piece played = SWORD and next cell =SHIELD or KING and cell after that = sword or fortress or empty castle
            if(piece==SWORD && (aGame.itsBoard.itsCells[bot_case.itsRow][bot_case.itsCol].itsPieceType==SHIELD) && (aGame.itsBoard.itsCells[bot_case_down.itsRow][bot_case_down.itsCol].itsCellType==FORTRESS||(aGame.itsBoard.itsCells[bot_case_down.itsRow][bot_case_down.itsCol].itsCellType==CASTLE && aGame.itsBoard.itsCells[bot_case_down.itsRow][bot_case_down.itsCol].itsPieceType==NONE)||aGame.itsBoard.itsCells[bot_case_down.itsRow][bot_case_down.itsCol].itsPieceType==SWORD)){
                // Delete the captured piece:
                aGame.itsBoard.itsCells[bot_case.itsRow][bot_case.itsCol].itsPieceType=NONE;

            }
            // For the defender:
            // Prepare the capture: if piece played =SHIELD or KING and next cell =SWORD, and cell after that =SHIELD or KING or Fortress or castle (filled or empty)
            else if((piece==SHIELD ||piece==KING) && (aGame.itsBoard.itsCells[bot_case.itsRow][bot_case.itsCol].itsPieceType==SWORD) && (aGame.itsBoard.itsCells[bot_case_down.itsRow][bot_case_down.itsCol].itsPieceType==SHIELD ||aGame.itsBoard.itsCells[bot_case_down.itsRow][bot_case_down.itsCol].itsPieceType==KING||aGame.itsBoard.itsCells[bot_case_down.itsRow][bot_case_down.itsCol].itsCellType==FORTRESS ||(aGame.itsBoard.itsCells[bot_case_down.itsRow][bot_case_down.itsCol].itsCellType==CASTLE))){
                // Delete the captured piece:
                aGame.itsBoard.itsCells[bot_case.itsRow][bot_case.itsCol].itsPieceType=NONE;
            }
        }
    }

    // Verify to the right:
    // Does the cell exist?
    if (isValidPosition(right_case, aGame.itsBoard)){
        // If yes:
        // Does the cell after exist?
        if(isValidPosition(right_case_right,aGame.itsBoard)){
            // If yes:
            // For the attacker:
            // Prepare the capture: if piece played = SWORD and next cell =SHIELD or KING and cell after that = sword or fortress or empty castle
            if(piece==SWORD && (aGame.itsBoard.itsCells[right_case.itsRow][right_case.itsCol].itsPieceType==SHIELD) && (aGame.itsBoard.itsCells[right_case_right.itsRow][right_case_right.itsCol].itsCellType==FORTRESS||(aGame.itsBoard.itsCells[right_case_right.itsRow][right_case_right.itsCol].itsCellType==CASTLE && aGame.itsBoard.itsCells[right_case_right.itsRow][right_case_right.itsCol].itsPieceType==NONE)||aGame.itsBoard.itsCells[right_case_right.itsRow][right_case_right.itsCol].itsPieceType==SWORD)){
                // Delete the captured piece:
                aGame.itsBoard.itsCells[right_case.itsRow][right_case.itsCol].itsPieceType=NONE;

            }
            // For the defender:
            // Prepare the capture: if piece played =SHIELD or KING and next cell =SWORD, and cell after that =SHIELD or KING or Fortress or castle (filled or empty)
            else if((piece==SHIELD ||piece==KING) && (aGame.itsBoard.itsCells[right_case.itsRow][right_case.itsCol].itsPieceType==SWORD) && (aGame.itsBoard.itsCells[right_case_right.itsRow][right_case_right.itsCol].itsPieceType==SHIELD ||aGame.itsBoard.itsCells[right_case_right.itsRow][right_case_right.itsCol].itsPieceType==KING||aGame.itsBoard.itsCells[right_case_right.itsRow][right_case_right.itsCol].itsCellType==FORTRESS ||(aGame.itsBoard.itsCells[right_case_right.itsRow][right_case_right.itsCol].itsCellType==CASTLE))){
                // Delete the captured piece:
                aGame.itsBoard.itsCells[right_case.itsRow][right_case.itsCol].itsPieceType=NONE;
            }
        }
    }

    // Verify to the left:
    // Does the cell exist?
    if (isValidPosition(left_case, aGame.itsBoard)){
        // If yes:
        // Does the cell after exist?
        if(isValidPosition(left_case_left,aGame.itsBoard)){
            // If yes:
            // For the attacker:
            // Prepare the capture: if piece played = SWORD and next cell =SHIELD or KING and cell after that = sword or fortress or empty castle
            if(piece==SWORD && (aGame.itsBoard.itsCells[left_case.itsRow][left_case.itsCol].itsPieceType==SHIELD) && (aGame.itsBoard.itsCells[left_case_left.itsRow][left_case_left.itsCol].itsCellType==FORTRESS||(aGame.itsBoard.itsCells[left_case_left.itsRow][left_case_left.itsCol].itsCellType==CASTLE && aGame.itsBoard.itsCells[left_case_left.itsRow][left_case_left.itsCol].itsPieceType==NONE)||aGame.itsBoard.itsCells[left_case_left.itsRow][left_case_left.itsCol].itsPieceType==SWORD)){
                // Delete the captured piece:
                aGame.itsBoard.itsCells[left_case.itsRow][left_case.itsCol].itsPieceType=NONE;

            }
            // For the defender:
            // Prepare the capture: if piece played =SHIELD or KING and next cell =SWORD, and cell after that =SHIELD or KING or Fortress or castle (filled or empty)
            else if((piece==SHIELD ||piece==KING) && (aGame.itsBoard.itsCells[left_case.itsRow][left_case.itsCol].itsPieceType==SWORD) && (aGame.itsBoard.itsCells[left_case_left.itsRow][left_case_left.itsCol].itsPieceType==SHIELD ||aGame.itsBoard.itsCells[left_case_left.itsRow][left_case_left.itsCol].itsPieceType==KING||aGame.itsBoard.itsCells[left_case_left.itsRow][left_case_left.itsCol].itsCellType==FORTRESS ||(aGame.itsBoard.itsCells[left_case_left.itsRow][left_case_left.itsCol].itsCellType==CASTLE))){
                // Delete the captured piece:
                aGame.itsBoard.itsCells[left_case.itsRow][left_case.itsCol].itsPieceType=NONE;
            }
        }
    }
    
}


/**
 * @brief Switches the active player.
 *
 * Toggles between Player1 and Player2 for alternating turns.
 *
 * @param aGame Reference to the Game object (updates `itsCurrentPlayer`).
 */
void switchCurrentPlayer(Game& aGame)
{
    // TODO: Implement player switch
    // If the current player is player 1, then it's player 2's turn to play
    if(aGame.itsCurrentPlayer->itsRole==ATTACK){
        // Change the current player (current player takes the name and role of player2):
        aGame.itsCurrentPlayer=&aGame.itsPlayer2;
        

    }
    // If the current player is player 2, then it's player 1's turn to play
    else if(aGame.itsCurrentPlayer->itsRole==DEFENSE){
        // Change the current player (current player takes the name and role of player1):
        aGame.itsCurrentPlayer=&aGame.itsPlayer1;

    }
    // If neither case is verified, display an error message:
    else{
        cout<<"ERROR : Aucun joueur ne joue "<<endl;

    }
}

// ============================================================================
// SECTION 5: ENDGAME & VICTORY
// ============================================================================

/**
 * @brief Checks if any SWORD pieces remain on the board.
 *
 * Scans entire board for at least one SWORD piece.
 *
 * @param aBoard The game board to check.
 * @return `true` if at least one SWORD exists, `false` if none remain.
 */
bool isSwordLeft(const Board& aBoard) {
    // TODO: Implement detection
    // Define usage variables:
    int size =(aBoard.itsSize==LITTLE)? 11:13;


    // Traverse the entirety of the board:
    for(int i=0;i<size;i++){
        for (int j=0;j<size;j++){
            // As soon as a cell is detected as occupied by a sword on the board, the function returns "true":
            if(aBoard.itsCells[i][j].itsPieceType==SWORD) return true;

        }
        
    }
    // If no SWORD piece has been discovered on the entire board, return "false":
    return false;
}
//traduit jusque là !!!

/**
 * @brief Gets the king's position on the board.
 *
 * Scans board to locate the KING piece.
 *
 * @param aBoard The game board to scan.
 * @return Position of the king, or {-1, -1} if not found.
 */
Position getKingPosition(const Board& aBoard) {
    // TODO : Implement king search
    // Note: same principle as with the SWORD piece
    // define working variables
    int size =(aBoard.itsSize==LITTLE)? 11:13;
    

    // scan the entire board
    for(int i=0;i<size;i++){
        for (int j=0;j<size;j++){
            // as soon as a cell is detected as occupied by the king, return its position
            // note: by embedding the king position detection in a condition,
            // we minimize memory impact and allow faster failure return
            if(aBoard.itsCells[i][j].itsPieceType==KING){
                // if the king is detected, return its coordinates
                return {i, j};
            }
        }
    }
    // if the king was not found, return the null position
    return {-1, -1};
}

bool isKingEscaped(const Board& aBoard) {
    // TODO : Implement escape check
    // define working variables
    int size =(aBoard.itsSize==LITTLE)? 11:13;
    bool output=false;
    // default value set to false to simplify failure handling

    // check the four corner cells depending on board size
    // (potentially different coordinates)

    // for the small board
    if(size ==11){
        // if top-left, top-right, bottom-left or bottom-right contains the king, return true
        if(aBoard.itsCells[0][0].itsPieceType==KING||
           aBoard.itsCells[0][10].itsPieceType==KING||
           aBoard.itsCells[10][0].itsPieceType==KING||
           aBoard.itsCells[10][10].itsPieceType==KING){
            output=true;
        }
        else{
            output=false;
        }
    }

    // for the big board
    else if (size==13){
        // if top-left, top-right, bottom-left or bottom-right contains the king, return true
        if(aBoard.itsCells[0][0].itsPieceType==KING||
           aBoard.itsCells[0][12].itsPieceType==KING||
           aBoard.itsCells[12][0].itsPieceType==KING||
           aBoard.itsCells[12][12].itsPieceType==KING){
            output=true;
        }
        else{
            output=false;
        }
    }

    return output;
}

bool isKingCapturedSimple(const Board& aBoard) {
    // TODO : Implement simple capture check
    // working variables
    bool top=false,bot=false,right=false,left=false;
    bool output=false;

    // 1)--retrieve the king position
    Position king_position = getKingPosition(aBoard);

    // relative positions:
    // top
    Position top_case;
    top_case.itsRow =king_position.itsRow-1;
    top_case.itsCol=king_position.itsCol;

    // bottom
    Position bot_case;
    bot_case.itsRow =king_position.itsRow+1;
    bot_case.itsCol=king_position.itsCol;

    // right
    Position right_case;
    right_case.itsRow =king_position.itsRow;
    right_case.itsCol=king_position.itsCol+1;

    // left
    Position left_case;
    left_case.itsRow =king_position.itsRow;
    left_case.itsCol=king_position.itsCol-1;

    // analyze adjacent cells starting from the king position

    // 2) scan surroundings
    // top cell

    // if the cell exists, check its content
    if(isValidPosition(top_case, aBoard)){
        if(aBoard.itsCells[top_case.itsRow][top_case.itsCol].itsPieceType==SWORD||
           aBoard.itsCells[top_case.itsRow][top_case.itsCol].itsCellType==CASTLE||
           aBoard.itsCells[top_case.itsRow][top_case.itsCol].itsCellType==FORTRESS){
            // if the cell is a castle, fortress, or occupied by a SWORD, mark it as hostile
            top=true;
        }
        // otherwise, mark it as non-hostile
        else{
            top=false;
        }
    }
    // if out of bounds, consider it hostile
    else{
        top=true;
    }

    // bottom cell
    if(isValidPosition(bot_case, aBoard)){
        if(aBoard.itsCells[bot_case.itsRow][bot_case.itsCol].itsPieceType==SWORD||
           aBoard.itsCells[bot_case.itsRow][bot_case.itsCol].itsCellType==CASTLE||
           aBoard.itsCells[bot_case.itsRow][bot_case.itsCol].itsCellType==FORTRESS){
            // mark hostile
            bot=true;
        }
        else{
            bot=false;
        }
    }
    else{
        bot=true;
    }

    // right cell
    if(isValidPosition(right_case, aBoard)){
        if(aBoard.itsCells[right_case.itsRow][right_case.itsCol].itsPieceType==SWORD||
           aBoard.itsCells[right_case.itsRow][right_case.itsCol].itsCellType==CASTLE||
           aBoard.itsCells[right_case.itsRow][right_case.itsCol].itsCellType==FORTRESS){
            // mark hostile
            right=true;
        }
        else{
            right=false;
        }
    }
    else{
        right=true;
    }

    // left cell
    if(isValidPosition(left_case, aBoard)){
        if(aBoard.itsCells[left_case.itsRow][left_case.itsCol].itsPieceType==SWORD||
           aBoard.itsCells[left_case.itsRow][left_case.itsCol].itsCellType==CASTLE||
           aBoard.itsCells[left_case.itsRow][left_case.itsCol].itsCellType==FORTRESS){
            // mark hostile
            left=true;
        }
        else{
            left=false;
        }
    }
    else{
        left=true;
    }

    // 3)--check if all adjacent cells are hostile
    if(top==true && bot==true && right==true && left==true){
        // if yes, return true
        output=true;
    }
    // otherwise, return false
    else{
        output=false;
    }

    return output;
}

bool isKingCapturedRecursive(const Board& aBoard, Position aKingPos, bool** isCellChecked) {
    // TODO: Implement recursive king capture check with escape detection
    return false;
}

bool isGameFinished(const Game& aGame)
{
    // TODO : Implement end-of-game detection

    // declare working variables
    bool output=false;

    // perform checks
    bool king_captured =isKingCapturedSimple(aGame.itsBoard);
    bool none_sword = isSwordLeft(aGame.itsBoard);
    bool king_safe = isKingEscaped(aGame.itsBoard);
    
    // check victory conditions
    if(king_captured==true||none_sword==false||king_safe==true){
        // if at least one condition is met, declare game finished
        output=true;
    }
    // otherwise, game is still ongoing
    else{
        output=false;
    }

    return output;
}

const Player* whoWon(const Game& aGame)
{
    // TODO : Implement winner detection

    // declare working variables
    const Player *winner=nullptr;

    // perform checks
    bool king_captured =isKingCapturedSimple(aGame.itsBoard);
    bool atleast_one_sword = isSwordLeft(aGame.itsBoard);
    bool king_safe = isKingEscaped(aGame.itsBoard);

    // is the game finished?
    if(isGameFinished(aGame)==true){
        // if yes, determine the winner

        // if the king is captured, attacker (player 1) wins
        if(king_captured==true){
            winner= &aGame.itsPlayer1;
        }
        // if no SWORD pieces remain or the king escaped, defender (player 2) wins
        else if(atleast_one_sword==false||king_safe==true){
            winner= &aGame.itsPlayer2;
        }
        // otherwise, something went wrong: draw
        else{
            // send output message to warn the user (to be clarified with instructors)
            cout<<"ERROR : draw!"<<endl;
            winner= nullptr;
        }
    }
    // if the game is not finished, return nullptr
    else{
        winner= nullptr;
    }
    return winner;
}
