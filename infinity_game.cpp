#include "Infinity_Game.h"
#include <iostream>

using namespace std;
using namespace bgf;

InfinityBoard::InfinityBoard() : Board<char>(3, 3, '.') {}

bool InfinityBoard::update_board(const Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();

    if (r < 0 || r >= rows || c < 0 || c >= columns) return false;
    if (board[r][c] != '.') return false;

    board[r][c] = sym;
    move_history.push_back({r, c});
    n_moves++;

  
    if (move_history.size() > 6) {
        auto oldest = move_history.front();
        move_history.pop_front();
        board[oldest.first][oldest.second] = '.';
    }

    return true;
}

bool InfinityBoard::is_win(const Player<char>& player) const {
    char s = player.get_symbol();

    for (int r = 0; r < 3; r++) {
        if (board[r][0] == s && board[r][1] == s && board[r][2] == s) return true;
    }
    for (int c = 0; c < 3; c++) {
        if (board[0][c] == s && board[1][c] == s && board[2][c] == s) return true;
    }
    if (board[0][0] == s && board[1][1] == s && board[2][2] == s) return true;
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;

    return false;
}

bool InfinityBoard::is_lose(const Player<char>& player) const {
    char opp = (player.get_symbol() == 'X') ? 'O' : 'X';
    for (int r = 0; r < 3; r++) {
        if (board[r][0] == opp && board[r][1] == opp && board[r][2] == opp) return true;
    }
    for (int c = 0; c < 3; c++) {
        if (board[0][c] == opp && board[1][c] == opp && board[2][c] == opp) return true;
    }
    if (board[0][0] == opp && board[1][1] == opp && board[2][2] == opp) return true;
    if (board[0][2] == opp && board[1][1] == opp && board[2][0] == opp) return true;

    return false;
}

bool InfinityBoard::is_draw(const Player<char>& player) const {
    return false;
}

vector<Move<char>> InfinityBoard::get_valid_moves(char sym) const {
    vector<Move<char>> moves;
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (board[r][c] == '.') {
                moves.push_back(Move<char>(r, c, sym));
            }
        }
    }
    return moves;
}

array<shared_ptr<Player<char>>, 2> InfinityConsoleUI::setup_players() {
    string n1 = prompt_player_name("Player 1 (X)");
    PlayerType t1 = prompt_player_type("Player 1 (X)");
    string n2 = prompt_player_name("Player 2 (O)");
    PlayerType t2 = prompt_player_type("Player 2 (O)");

    shared_ptr<Player<char>> p1;
    shared_ptr<Player<char>> p2;

    if (t1 == PlayerType::RANDOM)
        p1 = make_shared<RandomPlayer<char>>(n1, 'X');
    else
        p1 = make_shared<Player<char>>(n1, 'X', t1);

    if (t2 == PlayerType::RANDOM)
        p2 = make_shared<RandomPlayer<char>>(n2, 'O');
    else
        p2 = make_shared<Player<char>>(n2, 'O', t2);

    return {p1, p2};
}

optional<Move<char>> InfinityConsoleUI::get_human_move(const Player<char>& player) {
    int r, c;
    cout << player.get_name() << " (" << player.get_symbol() << ") row col (0-2): ";
    if (!(cin >> r >> c)) {
        cin.clear();
        cin.ignore(10000, '\n');
        return nullopt;
    }
    return Move<char>(r, c, player.get_symbol());
}
