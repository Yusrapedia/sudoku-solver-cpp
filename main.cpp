#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

const int SIZE = 9;
vector<vector<int>> board(SIZE, vector<int>(SIZE));

// Check if a number can be placed at board[row][col]
bool isValid(int row, int col, int num) {
    for (int i = 0; i < SIZE; i++) {
        if (board[row][i] == num || board[i][col] == num)
            return false;
    }

    int startRow = row - row % 3;
    int startCol = col - col % 3;

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[startRow + i][startCol + j] == num)
                return false;

    return true;
}

// Solve the board recursively
bool solve() {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (board[row][col] == 0) {
                for (int num = 1; num <= 9; num++) {
                    if (isValid(row, col, num)) {
                        board[row][col] = num;
                        if (solve()) return true;
                        board[row][col] = 0;
                    }
                }
                return false;
            }
        }
    }
    return true;
}

// Print the board with formatting
void printBoard() {
    for (int i = 0; i < SIZE; i++) {
        if (i % 3 == 0 && i != 0)
            cout << "---------------------" << endl;

        for (int j = 0; j < SIZE; j++) {
            if (j % 3 == 0 && j != 0)
                cout << "| ";
            cout << board[i][j] << " ";
        }
        cout << endl;
    }
}

// Load puzzle from a text file
void loadBoard(string filename) {
    ifstream file(filename);
    string line;
    for (int i = 0; i < SIZE && getline(file, line); i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = line[j] - '0';
        }
    }
    file.close();
}

int main() {
    loadBoard("puzzle.txt");

    cout << "Original Puzzle:\n";
    printBoard();

    if (solve()) {
        cout << "\nSolved Puzzle:\n";
        printBoard();
    } else {
        cout << "No solution exists.\n";
    }

    return 0;
}
