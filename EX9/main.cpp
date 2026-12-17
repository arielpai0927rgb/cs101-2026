#include <iostream>
#include <string>
using namespace std;

class TicTacToe {
private:
    char board[9];   
    int  player;     
    int  moves;     

   
    char cell(int i) const {
        return board[i] == ' ' ? char('1' + i) : board[i];
    }

    bool isWin() const {
        static const int lines[8][3] = {
            {0,1,2},{3,4,5},{6,7,8},   
            {0,3,6},{1,4,7},{2,5,8},   
            {0,4,8},{2,4,6}            
        };
        for (int i = 0; i < 8; i++) {
            char a = board[lines[i][0]];
            if (a != ' ' && a == board[lines[i][1]] && a == board[lines[i][2]])
                return true;
        }
        return false;
    }

public:
    TicTacToe() : player(1), moves(0) {
        for (int i = 0; i < 9; i++) board[i] = ' ';
    }

    void show() const {
        cout << "-- Tic Tac Toe -- CSIE@CGU\n";
        cout << "Player 1 (X)  -  Player 2 (O)\n\n";
        for (int r = 0; r < 3; r++) {
            cout << "  " << cell(r*3) << " | " << cell(r*3+1) << " | " << cell(r*3+2) << "\n";
            if (r < 2) cout << " ---+---+---\n";
        }
        cout << "\n";
    }

  
    bool play(int pos) {
        if (pos < 1 || pos > 9 || board[pos-1] != ' ') return false;
        board[pos-1] = (player == 1) ? 'X' : 'O';
        moves++;
        return true;
    }

    bool win()  const { return isWin(); }
    bool draw() const { return moves == 9 && !isWin(); }
    void nextPlayer() { player = (player == 1) ? 2 : 1; }
    int  current() const { return player; }

    void run() {
        bool retry = false;
        while (true) {
            show();
            if (retry) cout << "請重新輸入下一步\n";
            cout << "Player " << current() << ", 請輸入『1~9』的數字: ";

            string s;
            if (!(cin >> s)) return;
            int pos = (s.size() == 1 && s[0] >= '1' && s[0] <= '9') ? s[0] - '0' : 0;

            if (!play(pos)) { retry = true; continue; }
            retry = false;

            if (win())  { show(); cout << "==>Player " << current() << " win\n"; return; }
            if (draw()) { show(); cout << "==>Game draw\n"; return; }
            nextPlayer();
        }
    }
};

int main() {
    TicTacToe game;
    game.run();
    return 0;
}

