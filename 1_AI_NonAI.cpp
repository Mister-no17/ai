#include <iostream>
using namespace std;

char board[9];

// ---------- COMMON FUNCTIONS ----------

void resetBoard() {
    for(int i = 0; i < 9; i++)
        board[i] = '1' + i;
}

void showBoard() {
    cout << "\n";
    for(int i = 0; i < 9; i++) {
        cout << board[i] << " ";
        if(i % 3 == 2) cout << "\n";
    }
}

bool win() {
    int w[8][3] = {
        {0,1,2},{3,4,5},{6,7,8},
        {0,3,6},{1,4,7},{2,5,8},
        {0,4,8},{2,4,6}
    };
    for(int i = 0; i < 8; i++)
        if(board[w[i][0]] == board[w[i][1]] &&
           board[w[i][1]] == board[w[i][2]])
            return true;
    return false;
}

int aiMove() {   // Simple rule-based AI
    for(int i = 0; i < 9; i++)
        if(board[i] != 'X' && board[i] != 'O')
            return i;
    return -1;
}

// ---------- NON-AI ----------
void humanVsHuman() {
    resetBoard();
    char player = 'X';

    for(int turn = 0; turn < 9; ) {
        showBoard();
        int m;
        cout << "Player " << player << " move (1-9): ";
        cin >> m;

        if(m < 1 || m > 9 || board[m-1] == 'X' || board[m-1] == 'O') {
            cout << "Invalid move! Try again.\n";
            continue;
        }

        board[m-1] = player;

        if(win()) {
            showBoard();
            cout << "Player " << player << " wins!\n";
            return;
        }

        player = (player == 'X') ? 'O' : 'X';
        turn++;
    }

    showBoard();
    cout << "Draw!\n";
}

// ---------- AI ----------
void humanVsAI() {
    resetBoard();

    for(int turn = 0; turn < 9; ) {
        showBoard();

        if(turn % 2 == 0) {  // Human
            int m;
            cout << "Your move (1-9): ";
            cin >> m;

            if(m < 1 || m > 9 || board[m-1] == 'X' || board[m-1] == 'O') {
                cout << "Invalid move! Try again.\n";
                continue;
            }

            board[m-1] = 'X';
        } 
        else {              // Computer
            int m = aiMove();
            board[m] = 'O';
            cout << "Computer played\n";
        }

        if(win()) {
            showBoard();
            if(turn % 2 == 0) cout << "You win!\n";
            else cout << "Computer wins!\n";
            return;
        }

        turn++;
    }

    showBoard();
    cout << "Draw!\n";
}

// ---------- MAIN MENU ----------
int main() {
    int choice;

    do {
        cout << "\nTIC TAC TOE\n";
        cout << "1. Non-AI (Human vs Human)\n";
        cout << "2. AI (Human vs Computer)\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if(choice == 1)
            humanVsHuman();
        else if(choice == 2)
            humanVsAI();
        else if(choice != 3)
            cout << "Invalid choice!\n";

    } while(choice != 3);

    return 0;
}
