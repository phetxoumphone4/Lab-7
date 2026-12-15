/*******
Linden Phetxoumphone
Computer Science Fall 2026
December 14, 2026
Battleship Game
*******/

#include <iostream>
#include <stdlib.h>
#include <time.h>
#include <iomanip>

using namespace std;

const int SIZE = 10;

// Function prototypes

//Pre: An integer is needed from the user.
//Post: Returns an integer entered by the user.
int getInteger(const char prompt[]);

// Pre: A prompt is provided.
// Post: Returns an integer entered by the user.
void getPlacement(int& x, int& y, char& direction);

// Pre: Board is created and SIZE is defined.
// Post: Board is initialized with water.
void initializeBoard(char board[SIZE][SIZE]);

// Pre: Board display is needed.
// Post: Board is displayed with row and column numbers.
void displayBoard(char board[SIZE][SIZE]);

//Pre: Board, coordinates, ship size, and direction are provided.
//Post: Returns true if the ship can be placed at the given coordinates and direction without overlapping or going out of bounds.
bool validPlacement(char board[SIZE][SIZE], int x, int y,
    int shipSize, char direction);

// Pre: Ships information is provided. 
// Post: Ship is placed on the board without overlapping.
void placeShip(char board[SIZE][SIZE], int shipSize,
    const char shipName[], bool computer);

// Pre: Board is initialized. 
// Post: All five ships are placed on the board.
void placeAllShips(char board[SIZE][SIZE], bool computer);

//Pre: function is called when a player fires at a target.
//Post: Returns true if the target is hit.
bool fireAt(char target[SIZE][SIZE],
    char tracking[SIZE][SIZE], int x, int y);

//Pre: Ship count is needed.
//Post: Returns the number of ships remaining on the board.
int countShips(char board[SIZE][SIZE]);

// Pre: Show instructions is called before the game starts.
// Post: Instructions and ship list are displayed.
void showInstructions();

// Pre: Player's turn is called during the game.
// Post: Player must enter coordinates to fire at the computer's board. Returns true if the player wins.
bool playerTurn(char computerBoard[SIZE][SIZE],
    char guessBoard[SIZE][SIZE]);

// Pre: Computer's turn is called during the game.
// Post: Computer randomly selects coordinates to fire at the player's board. 
bool computerTurn(char playerBoard[SIZE][SIZE],
    char computerGuessBoard[SIZE][SIZE]);

// Pre: Game is called to start the game.
// Post: Game is played until one player wins or surrenders. 
bool playGame();

// Main function
int main()
{
    srand(time(NULL));

    
    int wins = 0, losses = 0;
    char playAgain;

    do
    {
		// Start the game and update wins/losses based on the result
        if (playGame())
            wins++;
        else
            losses++;

        cout << "\nWins: " << wins << endl;
        cout << "Losses: " << losses << endl;

        cout << "\nPlay again? (Y/N): ";
        cin >> playAgain;

    } while (playAgain == 'Y' || playAgain == 'y');

	// Display final score and exit
    cout << "\nThanks for playing Battleship!\n";

    return 0;
}

int getInteger(const char prompt[])
{
    int number;

	// Prompt the user for an integer and validate the input
    cout << prompt;
    cin >> number;

	// Check for input failure and clear the input stream if necessary
    while (cin.fail())
    {
		// Clear the error state and ignore invalid input
        cin.clear();
        cin.ignore(1000, '\n');

		// Prompt the user again for a valid integer
        cout << "Please enter a number: ";
        cin >> number;
    }

	// Ignore any remaining characters in the input stream
    cin.ignore(1000, '\n');
    return number;
}

void getPlacement(int& x, int& y, char& direction)
{
	// Prompt the user for X and Y coordinates and validate the input
    x = getInteger("Enter X coordinate (1-10): ");

    y = getInteger("Enter Y coordinate (1-10): ");

    cout << "Enter direction (H or V): ";
    cin >> direction;

	// Validate the direction input to ensure it is either 'H' or 'V'
    while (direction != 'H' && direction != 'h' &&
        direction != 'V' && direction != 'v')
    {
        cout << "Enter H or V: ";
        cin >> direction;
    }

	// Convert lowercase direction to uppercase for consistency
    if (direction == 'h')
        direction = 'H';

    if (direction == 'v')
        direction = 'V';

    cin.ignore(1000, '\n');
}

void initializeBoard(char board[SIZE][SIZE])
{
	// Fill the board with water symbol '~'
    for (int r = 0; r < SIZE; r++)
    {
		// Fill each row with water symbol '~'
        for (int c = 0; c < SIZE; c++)
            board[r][c] = '~';
    }
}

void displayBoard(char board[SIZE][SIZE])
{
	// Display the column numbers at the top of the board
    cout << "\nX";
    
	// Display column numbers with proper formatting
    for (int c = 1; c <= SIZE; c++)
        cout << setw(4) << c;

    cout << endl;

	// Display each row of the board with row numbers and cell contents
    for (int r = 0; r < SIZE; r++)
    {
        cout << setw(2) << r + 1;

		// Display each cell in the row with proper formatting
        for (int c = 0; c < SIZE; c++)
            cout << setw(4) << board[r][c];

        cout << endl;
    }
}

bool validPlacement(char board[SIZE][SIZE], int x, int y,
    int shipSize, char direction)
{
	// Check if the coordinates are within the valid range
    if (x < 1 || x > SIZE || y < 1 || y > SIZE)
        return false;

	// Check if the ship placement goes out of bounds based on direction and size
    if (direction == 'H' && x + shipSize - 1 > SIZE)
        return false;

    if (direction == 'V' && y + shipSize - 1 > SIZE)
        return false;

	// Check if the direction is valid (either 'H' or 'V')
    if (direction != 'H' && direction != 'V')
        return false;

    for (int i = 0; i < shipSize; i++)
    {
		// Calculate the row and column indices based on the starting coordinates and direction
        int r = y - 1;
        int c = x - 1;

		// Adjust the row or column index based on the direction and current ship segment
        if (direction == 'H')
            c += i;
        else
            r += i;

		// Check if the current cell is already occupied by another ship
        if (board[r][c] != '~')
            return false;
    }
	// If all checks pass, the placement is valid
    return true;
}

void placeShip(char board[SIZE][SIZE], int shipSize,
    const char shipName[], bool computer)
{
	// Prompt the user or computer to place a ship on the board
    int x, y;
    char direction;

	// Loop until a valid placement is found
    while (true)
    {
        if (computer)
        {
			// Randomly generate coordinates and direction for the computer's ship placement
            x = rand() % SIZE + 1;
            y = rand() % SIZE + 1;

            if (rand() % 2 == 0)
                direction = 'H';
            else
                direction = 'V';
        }
        else
        {
			// Prompt the user to place their ship with the specified name and size
            cout << "\nPlace your " << shipName
                << " (size " << shipSize << ").\n";

			// Get the placement coordinates and direction from the user
            getPlacement(x, y, direction);
        }

        //
        if (validPlacement(board, x, y, shipSize, direction))
            break;

		// If the placement is invalid, display an error message for the user
        if (!computer)
            cout << "Invalid placement! Try again.\n";
    }

	// Place the ship on the board by marking the cells with '#'
    for (int i = 0; i < shipSize; i++)
    {
		// Calculate the row and column indices based on the starting coordinates and direction
        int r = y - 1;
        int c = x - 1;

		// Adjust the row or column index based on the direction and current ship segment
        if (direction == 'H')
            c += i;
        else
            r += i;
		// Mark the cell on the board with '#' to indicate the presence of a ship
        board[r][c] = '#';
    }
}

void placeAllShips(char board[SIZE][SIZE], bool computer)
{
	// Place all five ships on the board with their respective sizes and names
    placeShip(board, 5, "Carrier", computer);
    placeShip(board, 4, "Battleship", computer);
    placeShip(board, 3, "Cruiser", computer);
    placeShip(board, 3, "Submarine", computer);
    placeShip(board, 2, "Destroyer", computer);
}

bool fireAt(char target[SIZE][SIZE],
    char tracking[SIZE][SIZE], int x, int y)
{
	// Check if the target coordinates are valid
    if (target[y - 1][x - 1] == '#')
    {
		// Mark the target and tracking boards with 'H' to indicate a hit
        target[y - 1][x - 1] = 'H';
        tracking[y - 1][x - 1] = 'H';
        return true;
    }

    target[y - 1][x - 1] = 'M';
    tracking[y - 1][x - 1] = 'M';

    return false;
}

int countShips(char board[SIZE][SIZE])
{
    int count = 0;

	// Count the number of ships remaining on the board by iterating through each cell
    for (int r = 0; r < SIZE; r++)
    {
        for (int c = 0; c < SIZE; c++)
        {
            if (board[r][c] == '#')
                count++;
        }
    }
	// Return the total count of ships remaining on the board
    return count;
}
void showInstructions()
{
    cout << "\nWelcome to Battleship!\n";
    cout << "You will place your ships on a 10x10 grid.\n";
    cout << "Coordinates are entered as x y (column, row).\n";

    cout << "\n~ = water   # = ship   H = hit   M = miss\n";

    cout << "\nShips:\n";
    cout << "Carrier (5)\n";
    cout << "Battleship (4)\n";
    cout << "Cruiser (3)\n";
    cout << "Submarine (3)\n";
    cout << "Destroyer (2)\n";
}

bool playerTurn(char computerBoard[SIZE][SIZE],
    char guessBoard[SIZE][SIZE])
{
    int x, y;
	// Prompt the player to enter coordinates to fire at the computer's board
    while (true)
    {
        x = getInteger("Enter X coordinate: ");
        y = getInteger("Enter Y coordinate: ");

		// Check if the coordinates are valid and if the player has already fired at that location
        if (x >= 1 && x <= SIZE &&
            y >= 1 && y <= SIZE &&
            guessBoard[y - 1][x - 1] == '~')
            break;

        cout << "Invalid or already fired at!\n";
    }

    if (fireAt(computerBoard, guessBoard, x, y))
        cout << "HIT!\n";
    else
        cout << "MISS!\n";

    cout << "\nYOUR GUESS GRID\n";
    displayBoard(guessBoard);

	// Check if the player has destroyed all of the computer's ships
    return countShips(computerBoard) == 0;
}

bool computerTurn(char playerBoard[SIZE][SIZE],
    char computerGuessBoard[SIZE][SIZE])
{
    int x, y;
    
	// Randomly select coordinates for the computer to fire at the player's board
    do
    {
        x = rand() % SIZE + 1;
        y = rand() % SIZE + 1;

    } while (computerGuessBoard[y - 1][x - 1] != '~');

    cout << "\nComputer fires at (" << x << ", " << y << ")\n";

    if (fireAt(playerBoard, computerGuessBoard, x, y))
        cout << "Computer HIT your ship!\n";
    else
        cout << "Computer MISSED!\n";

    cout << "\nYOUR SHIP GRID\n";
    displayBoard(playerBoard);

    return countShips(playerBoard) == 0;
}

bool playGame()
{
	// Initialize the boards for the player and computer
    char playerBoard[SIZE][SIZE];
    char playerGuessBoard[SIZE][SIZE];
    char computerBoard[SIZE][SIZE];
    char computerGuessBoard[SIZE][SIZE];

	// Initialize all boards with water
    initializeBoard(playerBoard);
    initializeBoard(playerGuessBoard);
    initializeBoard(computerBoard);
    initializeBoard(computerGuessBoard);

    showInstructions();

    cout << "\nYOUR SHIP GRID\n";
    displayBoard(playerBoard);

	// Place all ships for both the player and computer
    placeAllShips(playerBoard, false);
    placeAllShips(computerBoard, true);

    while (true)
    {
		// Display the main menu options for the player
        cout << "\n1. Fire at computer\n";
        cout << "2. View your ship grid\n";
        cout << "3. Surrender\n";

        int choice = getInteger("Enter choice: ");

        if (choice == 2)
            displayBoard(playerBoard);
        else if (choice == 3)
            return false;
        else if (choice == 1)
        {
			// Execute the player's turn and check if they have won
            if (playerTurn(computerBoard, playerGuessBoard))
            {
                cout << "You destroyed the computer fleet! You win!\n";
                return true;
            }

			// Execute the computer's turn and check if it has won
            if (computerTurn(playerBoard, computerGuessBoard))
            {
                cout << "Your fleet was destroyed! Computer wins!\n";
                return false;
            }
        }
        else
            cout << "Invalid choice!\n";
    }
}
