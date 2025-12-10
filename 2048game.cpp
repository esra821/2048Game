#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;

struct GameState {
    vector<vector<int>> board;
    int score;
    int bestScore;
};

GameState createEmptyGame(int size) {
    GameState game;
    game.board = vector<vector<int>>(size, vector<int>(size, 0));
    game.score = 0;
    game.bestScore = 0;
    return game;
}

GameState addRandomCell(GameState game, int size) {
    vector<int> emptyRows;
    vector<int> emptyCols;

    for (int row = 0; row < size; row++) {
        for (int col = 0; col < size; col++) {
            if (game.board[row][col] == 0) {
                emptyRows.push_back(row);
                emptyCols.push_back(col);
            }
        }
    }

    if (emptyRows.empty()) {
        return game;
    }

    int index = rand() % emptyRows.size();
    int row = emptyRows[index];
    int col = emptyCols[index];

    int valueChance = rand() % 10;
    if (valueChance < 9) {
        game.board[row][col] = 2;
    } else {
        game.board[row][col] = 4;
    }

    return game;
}

GameState startNewGame(int size, int previousBest) {
    GameState game = createEmptyGame(size);
    game.bestScore = previousBest;
    game = addRandomCell(game, size);
    game = addRandomCell(game, size);
    return game;
}

void printBoard(GameState game, int size) {
    cout << "\nScore: " << game.score << "    Best: " << game.bestScore << "\n\n";

    for (int row = 0; row < size; row++) {
        for (int col = 0; col < size; col++) {
            cout << "+------";
        }
        cout << "+\n";

        for (int col = 0; col < size; col++) {
            if (game.board[row][col] == 0) {
                cout << "|" << setw(6) << "";
            } else {
                cout << "|" << setw(6) << game.board[row][col];
            }
        }
        cout << "|\n";
    }

    for (int col = 0; col < size; col++) {
        cout << "+------";
    }
    cout << "+\n";
}

bool boardsEqual(GameState a, GameState b, int size) {
    for (int row = 0; row < size; row++) {
        for (int col = 0; col < size; col++) {
            if (a.board[row][col] != b.board[row][col]) {
                return false;
            }
        }
    }
    return true;
}

GameState moveLeft(GameState game, int size) {
    for (int row = 0; row < size; row++) {
        vector<int> temp;
        for (int col = 0; col < size; col++) {
            if (game.board[row][col] != 0) {
                temp.push_back(game.board[row][col]);
            }
        }

        vector<int> newRow;
        int index = 0;
        while (index < (int)temp.size()) {
            if (index + 1 < (int)temp.size()) {
                if (temp[index] == temp[index + 1]) {
                    int merged = temp[index] * 2;
                    newRow.push_back(merged);
                    game.score += merged;
                    index += 2;
                } else {
                    newRow.push_back(temp[index]);
                    index++;
                }
            } else {
                newRow.push_back(temp[index]);
                index++;
            }
        }
        while ((int)newRow.size() < size) {
            newRow.push_back(0);
        }
        for (int col = 0; col < size; col++) {
            game.board[row][col] = newRow[col];
        }
    }
    return game;
}

GameState moveRight(GameState game, int size) {
    for (int row = 0; row < size; row++) {
        vector<int> temp;
        for (int col = size - 1; col >= 0; col--) {
            if (game.board[row][col] != 0) {
                temp.push_back(game.board[row][col]);
            }
        }

        vector<int> newRow;
        int index = 0;
        while (index < (int)temp.size()) {
            if (index + 1 < (int)temp.size()) {
                if (temp[index] == temp[index + 1]) {
                    int merged = temp[index] * 2;
                    newRow.push_back(merged);
                    game.score += merged;
                    index += 2;
                } else {
                    newRow.push_back(temp[index]);
                    index++;
                }
            } else {
                newRow.push_back(temp[index]);
                index++;
            }
        }
        while ((int)newRow.size() < size) {
            newRow.push_back(0);
        }
        int colIndex = 0;
        for (int col = size - 1; col >= 0; col--) {
            game.board[row][col] = newRow[colIndex];
            colIndex++;
        }
    }
    return game;
}

GameState moveUp(GameState game, int size) {
    for (int col = 0; col < size; col++) {
        vector<int> temp;
        for (int row = 0; row < size; row++) {
            if (game.board[row][col] != 0) {
                temp.push_back(game.board[row][col]);
            }
        }

        vector<int> newCol;
        int index = 0;
        while (index < (int)temp.size()) {
            if (index + 1 < (int)temp.size()) {
                if (temp[index] == temp[index + 1]) {
                    int merged = temp[index] * 2;
                    newCol.push_back(merged);
                    game.score += merged;
                    index += 2;
                } else {
                    newCol.push_back(temp[index]);
                    index++;
                }
            } else {
                newCol.push_back(temp[index]);
                index++;
            }
        }
        while ((int)newCol.size() < size) {
            newCol.push_back(0);
        }
        for (int row = 0; row < size; row++) {
            game.board[row][col] = newCol[row];
        }
    }
    return game;
}

GameState moveDown(GameState game, int size) {
    for (int col = 0; col < size; col++) {
        vector<int> temp;
        for (int row = size - 1; row >= 0; row--) {
            if (game.board[row][col] != 0) {
                temp.push_back(game.board[row][col]);
            }
        }

        vector<int> newCol;
        int index = 0;
        while (index < (int)temp.size()) {
            if (index + 1 < (int)temp.size()) {
                if (temp[index] == temp[index + 1]) {
                    int merged = temp[index] * 2;
                    newCol.push_back(merged);
                    game.score += merged;
                    index += 2;
                } else {
                    newCol.push_back(temp[index]);
                    index++;
                }
            } else {
                newCol.push_back(temp[index]);
                index++;
            }
        }
        while ((int)newCol.size() < size) {
            newCol.push_back(0);
        }
        int rowIndex = 0;
        for (int row = size - 1; row >= 0; row--) {
            game.board[row][col] = newCol[rowIndex];
            rowIndex++;
        }
    }
    return game;
}

bool canMove(GameState game, int size) {
    // Any empty cell?
    for (int row = 0; row < size; row++) {
        for (int col = 0; col < size; col++) {
            if (game.board[row][col] == 0) {
                return true;
            }
        }
    }

    // Horizontal merges
    for (int row = 0; row < size; row++) {
        for (int col = 0; col < size - 1; col++) {
            if (game.board[row][col] == game.board[row][col + 1]) {
                return true;
            }
        }
    }

    // Vertical merges
    for (int col = 0; col < size; col++) {
        for (int row = 0; row < size - 1; row++) {
            if (game.board[row][col] == game.board[row + 1][col]) {
                return true;
            }
        }
    }

    return false;
}

int main() {
    srand((unsigned int)time(0));

    int size = 4;
    cout << "Enter grid size (4 for 4x4, 5 for 5x5, 6 for 6x6). ";
    cout << "If you just type a letter later, default is 4.\n";
    int inputSize;

    if (cin >> inputSize) {
        if (inputSize >= 4) {
            if (inputSize <= 6) {
                size = inputSize;
            }
        }
    } 

    int best = 0;
    GameState game = startNewGame(size, best);

    char command;
    bool running = true;

    while (running) {
        printBoard(game, size);
        cout << "Controls: w = up, s = down, a = left, d = right\n";
        cout << "r = reset game, q = quit\n";
        cout << "Enter command: ";
        cin >> command;

        if (command == 'q') {
            running = false;
            break;
        }

        if (command == 'r') {
            if (game.score > game.bestScore) {
                game.bestScore = game.score;
            }
            best = game.bestScore;
            game = startNewGame(size, best);
            continue;
        }

        GameState before = game;

        if (command == 'w') {
            game = moveUp(game, size);
        } else if (command == 'a') {
            game = moveLeft(game, size);
        } else if (command == 's') {
            game = moveDown(game, size);
        } else if (command == 'd') {
            game = moveRight(game, size);
        } else {
            cout << "Invalid input. Use w, a, s, d, r, or q.\n";
            continue;
        }

        if (!boardsEqual(before, game, size)) {
            game = addRandomCell(game, size);
        }

        if (game.score > game.bestScore) {
            game.bestScore = game.score;
        }

        if (!canMove(game, size)) {
            printBoard(game, size);
            cout << "Game over! Final score: " << game.score << endl;
            cout << "Press r to reset or q to quit: ";
            cin >> command;
            if (command == 'r') {
                if (game.score > game.bestScore) {
                    game.bestScore = game.score;
                }
                best = game.bestScore;
                game = startNewGame(size, best);
            } else {
                running = false;
            }
        }
    }

    cout << "Thanks for playing 2048!\n";
    return 0;
}
