#include <iostream>
#include <limits>
using namespace std;

char board[3][3];

// ---------- COMMON HELPER FUNCTIONS ----------

void resetBoard() {
    char c = '1';
    for(int i = 0; i < 3; i++)
        for(int j = 0; j < 3; j++)
            board[i][j] = c++;
}

void printBoard() {
    cout << "\n";
    for(int i = 0; i < 3; i++) {
        cout << " ";
        for(int j = 0; j < 3; j++) {
            cout << board[i][j];
            if(j < 2) cout << " | ";
        }
        cout << "\n";
        if(i < 2) cout << "---+---+---\n";
    }
    cout << "\n";
}

bool isMovesLeft() {
    for(int i = 0; i < 3; i++)
        for(int j = 0; j < 3; j++)
            if(board[i][j] != 'X' && board[i][j] != 'O')
                return true;
    return false;
}

char checkWin() {
    // rows
    for(int i = 0; i < 3; i++)
        if(board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return board[i][0];
    // cols
    for(int j = 0; j < 3; j++)
        if(board[0][j] == board[1][j] && board[1][j] == board[2][j])
            return board[0][j];
    // diagonals
    if(board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return board[0][0];
    if(board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return board[0][2];
    return ' '; // no winner yet
}

bool placeMove(int cell, char symbol) {
    if(cell < 1 || cell > 9) return false;
    int r = (cell - 1) / 3;
    int c = (cell - 1) % 3;
    if(board[r][c] == 'X' || board[r][c] == 'O') return false;
    board[r][c] = symbol;
    return true;
}

// ---------- NON-AI TECHNIQUE: HUMAN vs HUMAN ----------

void playHumanVsHuman() {
    resetBoard();
    char current = 'X';
    while(true) {
        printBoard();
        cout << "Player " << current << ", enter cell (1-9): ";
        int cell;
        cin >> cell;
        if(!placeMove(cell, current)) {
            cout << "Invalid move, try again.\n";
            continue;
        }

        char winner = checkWin();
        if(winner == 'X' || winner == 'O') {
            printBoard();
            cout << "Player " << winner << " wins!\n";
            break;
        }
        if(!isMovesLeft()) {
            printBoard();
            cout << "It's a draw!\n";
            break;
        }

        current = (current == 'X' ? 'O' : 'X');
    }
}

// ---------- AI TECHNIQUE: HUMAN vs COMPUTER (Minimax) ----------

int evaluateBoard() {
    char winner = checkWin();
    if(winner == 'O') return +10;   // AI
    if(winner == 'X') return -10;   // Human
    return 0;
}

int minimax(bool isMax) {
    int score = evaluateBoard();
    if(score == 10 || score == -10) return score;
    if(!isMovesLeft()) return 0;

    if(isMax) {
        int best = -1000;
        for(int i = 0; i < 3; i++) {
            for(int j = 0; j < 3; j++) {
                if(board[i][j] != 'X' && board[i][j] != 'O') {
                    char backup = board[i][j];
                    board[i][j] = 'O'; // AI move
                    best = max(best, minimax(false));
                    board[i][j] = backup;
                }
            }
        }
        return best;
    } else {
        int best = 1000;
        for(int i = 0; i < 3; i++) {
            for(int j = 0; j < 3; j++) {
                if(board[i][j] != 'X' && board[i][j] != 'O') {
                    char backup = board[i][j];
                    board[i][j] = 'X'; // Human move
                    best = min(best, minimax(true));
                    board[i][j] = backup;
                }
            }
        }
        return best;
    }
}

int findBestMove() {
    int bestVal = -1000;
    int bestCell = -1;

    for(int cell = 1; cell <= 9; cell++) {
        int r = (cell - 1) / 3;
        int c = (cell - 1) % 3;
        if(board[r][c] != 'X' && board[r][c] != 'O') {
            char backup = board[r][c];
            board[r][c] = 'O'; // try AI move
            int moveVal = minimax(false);
            board[r][c] = backup;
            if(moveVal > bestVal) {
                bestVal = moveVal;
                bestCell = cell;
            }
        }
    }
    return bestCell;
}

void playHumanVsAI() {
    resetBoard();
    char human = 'X';
    char ai    = 'O';
    char current = human;

    while(true) {
        printBoard();
        if(current == human) {
            cout << "Your turn (X). Enter cell (1-9): ";
            int cell;
            cin >> cell;
            if(!placeMove(cell, human)) {
                cout << "Invalid move, try again.\n";
                continue;
            }
        } else {
            cout << "Computer's turn (O)...\n";
            int bestCell = findBestMove();
            placeMove(bestCell, ai);
        }

        char winner = checkWin();
        if(winner == human) {
            printBoard();
            cout << "You win!\n";
            break;
        } else if(winner == ai) {
            printBoard();
            cout << "Computer wins!\n";
            break;
        } else if(!isMovesLeft()) {
            printBoard();
            cout << "It's a draw!\n";
            break;
        }

        current = (current == human ? ai : human);
    }
}

// ---------- MAIN ----------

int main() {
    int choice;
    do {
        cout << "TIC TAC TOE\n";
        cout << "1. Non-AI: Human vs Human\n";
        cout << "2. AI: Human vs Computer (Minimax)\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if(choice == 1)      playHumanVsHuman();
        else if(choice == 2) playHumanVsAI();
        else if(choice != 3) cout << "Invalid choice.\n";

    } while(choice != 3);

    return 0;
}
