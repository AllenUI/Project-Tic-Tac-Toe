#include <iostream>
#include <map>
#include <set>
#include <list>
#include <stack>
#include <queue>
#include <array>
#include <algorithm>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

//----------------------------------------------
//               Board Class
//----------------------------------------------
class Board {
private:
    map<int, char> board;              // Stores X, O, or empty
    set<int> availableMoves;           // Tracks available moves
    stack<int> moveHistory;            // Move history for undo
    list<set<int>> winPatterns;        // Winning combinations

public:
    Board();
    void resetBoard();
    void displayBoard() const;
    bool isMoveAvailable(int cell) const;
    bool makeMove(int cell, char mark);
    bool undoLastMove();
    bool boardFull() const;
    bool checkWin(char mark) const;
    const set<int>& getAvailableMoves() const;
};

Board::Board() {
    resetBoard();
    //Define winning patterns
    winPatterns.push_back({ 1,2,3 });
    winPatterns.push_back({ 4,5,6 });
    winPatterns.push_back({ 7,8,9 });
    winPatterns.push_back({ 1,4,7 });
    winPatterns.push_back({ 2,5,8 });
    winPatterns.push_back({ 3,6,9 });
    winPatterns.push_back({ 1,5,9 });
    winPatterns.push_back({ 3,5,7 });
}

void Board::resetBoard() {
    board.clear();
    availableMoves.clear();
    while (!moveHistory.empty()) moveHistory.pop();
    for (int i = 1; i <= 9; ++i) {
        board[i] = ' ';
        availableMoves.insert(i);
    }
}

void Board::displayBoard() const {
    cout << "\n-------------\n";
    for (int i = 1; i <= 9; ++i) {
        char displayChar = board.at(i);
        if (displayChar == ' ') displayChar = '0' + i; //Show numbers for empty cells
        cout << "| " << displayChar << " ";
        if (i % 3 == 0) cout << "|\n-------------\n";
    }
}

bool Board::isMoveAvailable(int cell) const {
    return availableMoves.find(cell) != availableMoves.end();
}

bool Board::makeMove(int cell, char mark) {
    if (!isMoveAvailable(cell)) return false;
    board[cell] = mark;
    availableMoves.erase(cell);
    moveHistory.push(cell);
    return true;
}

bool Board::undoLastMove() {
    if (moveHistory.empty()) return false;
    int last = moveHistory.top(); moveHistory.pop();
    board[last] = ' ';
    availableMoves.insert(last);
    return true;
}

bool Board::boardFull() const {
    return availableMoves.empty();
}

bool Board::checkWin(char mark) const {
    for (auto it = winPatterns.begin(); it != winPatterns.end(); ++it) {
        bool win = all_of(it->begin(), it->end(), [&](int cell) { return board.at(cell) == mark; });
        if (win) return true;
    }
    return false;
}

const set<int>& Board::getAvailableMoves() const {
    return availableMoves;
}

//----------------------------------------------
//            TicTacToeGame Class
//----------------------------------------------
class TicTacToeGame {
private:
    Board board;
    queue<string> turnOrder;
    array<int, 2> scores; // [User, computer]
    string userName, computerName;

public:
    TicTacToeGame();
    void displayScores() const;
    void displayLeader() const;
    int& getUserScore();
    int& getComputerScore();
    int promptMove();
    int computerMove();
    void playRound();
    void mainMenu();
};

TicTacToeGame::TicTacToeGame() {
    userName = "User";
    computerName = "Computer";
    turnOrder.push(userName);
    turnOrder.push(computerName);
    scores = { 0,0 };
    srand(time(0)); //Seed random
}

void TicTacToeGame::displayScores() const {
    cout << "\n=== SCORES ===\n";
    cout << userName << ": " << scores[0] << "\n";
    cout << computerName << ": " << scores[1] << "\n================\n";
    const_cast<TicTacToeGame*>(this)->displayLeader();
}

void TicTacToeGame::displayLeader() const {
    int maxScore = max(scores[0], scores[1]);
    int minScore = min(scores[0], scores[1]);

    cout << "Current Leader: ";
    if (scores[0] == maxScore && scores[0] != scores[1]) cout << userName << endl;
    else if (scores[1] == maxScore && scores[0] != scores[1]) cout << computerName << endl;
    else cout << "Tie!" << endl;

    cout << "High Score: " << maxScore << ", Low Score: " << minScore << endl;
}

int& TicTacToeGame::getUserScore() { return scores[0]; }
int& TicTacToeGame::getComputerScore() { return scores[1]; }

//----------------------------------------------
//               User Input
//----------------------------------------------
int TicTacToeGame::promptMove() {
    while (true) {
        cout << "Enter move [1-9] or 0 to undo: ";
        string input; cin >> input;
        bool valid = all_of(input.begin(), input.end(), ::isdigit);
        if (!valid) { cout << "Invalid input.\n"; continue; }

        int cell = 0;
        for (char c : input) cell = cell * 10 + (c - '0');

        if (cell == 0) return -1;
        if (cell < 1 || cell > 9) { cout << "Enter 1-9.\n"; continue; }
        if (!board.isMoveAvailable(cell)) { cout << "Spot taken.\n"; continue; }
        return cell;
    }
}

//----------------------------------------------
//Computer Move (basic strategy + random fallback)
//----------------------------------------------
int TicTacToeGame::computerMove() {
    const set<int>& moves = board.getAvailableMoves();

    // 1. Win if possible
    for (int m : moves) {
        Board temp = board;
        temp.makeMove(m, 'O');
        if (temp.checkWin('O')) return m;
    }

    // 2. Block human
    for (int m : moves) {
        Board temp = board;
        temp.makeMove(m, 'X');
        if (temp.checkWin('X')) return m;
    }

    // 3. Otherwise choose random spot
    int index = rand() % moves.size();
    auto it = moves.begin();
    advance(it, index);
    return *it;
}

//----------------------------------------------
//              Play a Round
//----------------------------------------------
void TicTacToeGame::playRound() {
    board.resetBoard();
    cout << "\n=== New Round ===\n";
    queue<string> localOrder = turnOrder;
    bool over = false;

    while (!over) {
        string current = localOrder.front(); localOrder.pop(); localOrder.push(current);
        board.displayBoard();
        int cell = -1;

        if (current == userName) {
            cell = promptMove();
            if (cell == -1) { board.undoLastMove(); continue; }
        }
        else {
            cell = computerMove();
            cout << computerName << " chooses: " << cell << "\n";
        }

        char mark = (current == userName) ? 'X' : 'O';
        board.makeMove(cell, mark);

        if (board.checkWin(mark)) {
            board.displayBoard();
            cout << current << " wins!\n";
            if (current == userName) getUserScore()++; else getComputerScore()++;
            over = true; continue;
        }

        if (board.boardFull()) {
            board.displayBoard();
            cout << "Draw!\n";
            over = true;
        }
    }
}

//----------------------------------------------
//                 Main Menu
//----------------------------------------------
void TicTacToeGame::mainMenu() {
    cout << "=== TIC TAC TOE ===\n";
    bool keepPlaying = true;
    while (keepPlaying) {
        displayScores();
        cout << "1.Play Round  2.Quit\nChoice: ";
        string choice; cin >> choice;
        if (choice == "1") playRound();
        else if (choice == "2") keepPlaying = false;
        else cout << "Invalid.\n";
    }
    cout << "Final Scores:\n"; displayScores();
    cout << "Thanks for playing!\n";
}

//Main
int main() {
    TicTacToeGame game;
    game.mainMenu();
    return 0;
}