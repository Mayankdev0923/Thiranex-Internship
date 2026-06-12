#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

char board[3][3];
char human = 'X';
char computer = 'O';

void initBoard() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = ' ';
        }
    }
}

void displayBoard() {
    cout << "\n";
    for (int i = 0; i < 3; i++) {
        cout << " " << board[i][0] << " | " << board[i][1] << " | " << board[i][2] << "\n";
        if (i < 2) cout << "-----------\n";
    }
    cout << "\n";
}

bool isSpaceEmpty(int pos) {
    int row = (pos - 1) / 3;
    int col = (pos - 1) % 3;
    return board[row][col] == ' ';
}

void makeMove(int pos, char player) {
    int row = (pos - 1) / 3;
    int col = (pos - 1) % 3;
    board[row][col] = player;
}

bool checkWin(char player) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
            return true;
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
            return true;
    }
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
        return true;
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
        return true;
    
    return false;
}

bool isBoardFull() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') return false;
        }
    }
    return true;
}

int getComputerMove() {
    for (int i = 1; i <= 9; i++) {
        if (isSpaceEmpty(i)) {
            int row = (i - 1) / 3;
            int col = (i - 1) % 3;
            board[row][col] = computer;
            
            if (checkWin(computer)) {
                board[row][col] = ' ';
                return i;
            }
            board[row][col] = ' ';
        }
    }
    
    for (int i = 1; i <= 9; i++) {
        if (isSpaceEmpty(i)) {
            int row = (i - 1) / 3;
            int col = (i - 1) % 3;
            board[row][col] = human;
            
            if (checkWin(human)) {
                board[row][col] = ' ';
                return i;
            }
            board[row][col] = ' ';
        }
    }
    
    int corners[] = {1, 3, 7, 9};
    for (int i = 0; i < 4; i++) {
        if (isSpaceEmpty(corners[i])) return corners[i];
    }
    
    if (isSpaceEmpty(5)) return 5;
    
    for (int i = 1; i <= 9; i++) {
        if (isSpaceEmpty(i)) return i;
    }
    
    return -1;
}

void playGame() {
    initBoard();
    int move;
    
    cout << "Tic Tac Toe Game - You are X, Computer is O\n";
    cout << "Positions: 1-9 (left to right, top to bottom)\n";
    
    while (true) {
        displayBoard();
        
        cout << "Your move (1-9): ";
        cin >> move;
        
        if (move < 1 || move > 9 || !isSpaceEmpty(move)) {
            cout << "Invalid move!\n";
            continue;
        }
        
        makeMove(move, human);
        
        if (checkWin(human)) {
            displayBoard();
            cout << "You won!\n";
            return;
        }
        
        if (isBoardFull()) {
            displayBoard();
            cout << "Draw!\n";
            return;
        }
        
        move = getComputerMove();
        if (move != -1) {
            makeMove(move, computer);
            cout << "Computer plays: " << move << "\n";
        }
        
        if (checkWin(computer)) {
            displayBoard();
            cout << "Computer won!\n";
            return;
        }
        
        if (isBoardFull()) {
            displayBoard();
            cout << "Draw!\n";
            return;
        }
    }
}

int main() {
    srand(time(0));
    char playAgain;
    
    cout << "Welcome to Tic Tac Toe!\n";
    
    while (true) {
        playGame();
        
        cout << "\nPlay again? (y/n): ";
        cin >> playAgain;
        
        if (playAgain != 'y' && playAgain != 'Y') {
            cout << "Thanks for playing!\n";
            break;
        }
    }
    
    return 0;
}