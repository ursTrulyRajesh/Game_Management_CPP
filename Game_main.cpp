#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Function to display the Tic-Tac-Toe game board
void displayBoard(const vector<vector<char>>& board) {
    cout << "\n    1   2   3 " << endl;
    cout << "  -------------" << endl;
    for (int i = 0; i < 3; i++) {
        cout << i + 1 << " | ";
        for (int j = 0; j < 3; j++) {
            cout << board[i][j] << " | ";
        }
        cout << "\n  -------------" << endl;
    }
}

// Function to check if any player has won the game
bool checkWin(const vector<vector<char>>& board, char player) {
    // Check rows and columns
    for (int i = 0; i < 3; i++) {
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player)) {
            return true;
        }
    }
    // Check diagonals
    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player)) {
        return true;
    }
    return false;
}

// Function to check if the board is completely full (Draw match)
bool checkDraw(const vector<vector<char>>& board) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') return false;
        }
    }
    return true;
}

// Master execution function for the game logic
void playGame() {
    vector<vector<char>> board(3, vector<char>(3, ' '));
    char currentPlayer = 'X';
    int row, col;
    bool gameRunning = true;

    cout << "\n=============================================" << endl;
    cout << "          WELCOME TO TIC-TAC-TOE GAME        " << endl;
    cout << "=============================================" << endl;

    while (gameRunning) {
        displayBoard(board);
        cout << "\nPlayer " << currentPlayer << "'s turn." << endl;
        cout << "Enter row (1-3) and column (1-3) separated by space: ";
        cin >> row >> col;

        // Validation for user input boundaries
        if (row < 1 || row > 3 || col < 1 || col > 3) {
            cout << " Invalid input! Please enter numbers between 1 and 3." << endl;
            continue;
        }

        // Adjusting 1-based index to 0-based index for matrix
        row--;
        col--;

        // Check if slot is already occupied
        if (board[row][col] != ' ') {
            cout << " Slot already filled! Try another position." << endl;
            continue;
        }

        // Place the player's marker
        board[row][col] = currentPlayer;

        // Verify status outcomes
        if (checkWin(board, currentPlayer)) {
            displayBoard(board);
            cout << "\n Congratulations! Player " << currentPlayer << " wins the game! 🎉" << endl;
            gameRunning = false;
        } else if (checkDraw(board)) {
            displayBoard(board);
            cout << "\n It's a Draw match! Good game both of you." << endl;
            gameRunning = false;
        } else {
            // Switch player turns
            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
        }
    }
}

int main() {
    char replayChoice;
    do {
        playGame();
        cout << "\nDo you want to play again? (y/n): ";
        cin >> replayChoice;
    } while (replayChoice == 'y' || replayChoice == 'Y');

    cout << "\nThank you for playing Mini Games C++! Exiting..." << endl;
    return 0;
}