#include "Misere_Game.h"
#include <cctype>
#include <iostream>

using namespace std;
using namespace bgf;

MisereBoard::MisereBoard() : Board<char>(3, 3, '.') {}

bool MisereBoard::three_in_a_row(char s) const {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) return true;
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) return true;
    }
    if (board[0][0] == s && board[1][1] == s && board[2][2] == s) return true;
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;
    return false;
}

bool MisereBoard::update_board(const Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char s = toupper(move.get_symbol());

    if (!in_bounds(r, c) || board[r][c] != '.') return false;
    if (s != 'X' && s != 'O') return false;

    board[r][c] = s;
    n_moves++;
    return true;
}

bool MisereBoard::is_win(const Player<char>&) const {
    return false;
}

bool MisereBoard::is_lose(const Player<char>& player) const {
    return three_in_a_row(player.get_symbol());
}

bool MisereBoard::is_draw(const Player<char>&) const {
    return n_moves == 9 && !three_in_a_row('X') && !three_in_a_row('O');
}

vector<Move<char>> MisereBoard::get_valid_moves(char sym) const {
    vector<Move<char>> moves;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == '.') moves.push_back(Move<char>(i, j, sym));
    return moves;
}

array<shared_ptr<Player<char>>, 2> MisereConsoleUI::setup_players() {
    string n1 = prompt_player_name("Player 1");
    PlayerType t1 = prompt_player_type("Player 1");
    string n2 = prompt_player_name("Player 2");
    PlayerType t2 = prompt_player_type("Player 2");

    shared_ptr<Player<char>> p1, p2;
    if (t1 == PlayerType::RANDOM) p1 = make_shared<RandomPlayer<char>>(n1, 'X');
    else p1 = make_shared<Player<char>>(n1, 'X', PlayerType::HUMAN);

    if (t2 == PlayerType::RANDOM) p2 = make_shared<RandomPlayer<char>>(n2, 'O');
    else p2 = make_shared<Player<char>>(n2, 'O', PlayerType::HUMAN);

    return { p1, p2 };
}

optional<Move<char>> MisereConsoleUI::get_human_move(const Player<char>& player) {
    int r, c;
    cout << player.get_name() << " (" << player.get_symbol() << ") row col: ";
    if (!(cin >> r >> c)) {
        cin.clear();
        cin.ignore(10000, '\n');
        return nullopt;
    }
    return Move<char>(r, c, player.get_symbol());
}
