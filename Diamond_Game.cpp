#include "Diamond_Game.h"
#include <cctype>
#include <cstdlib>
#include <iostream>

using namespace std;
using namespace bgf;

DiamondBoard::DiamondBoard() : Board<char>(5, 5, ' ') {
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++)
            if (in_diamond(i, j)) board[i][j] = '.';
}

bool DiamondBoard::in_diamond(int r, int c) const {
    return in_bounds(r, c) && (abs(r - 2) + abs(c - 2) <= 2);
}

bool DiamondBoard::win_line(char s) const {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (board[i][j] != s) continue;
            if (in_diamond(i, j + 1) && in_diamond(i, j + 2) &&
                board[i][j + 1] == s && board[i][j + 2] == s) return true;
            if (in_diamond(i + 1, j) && in_diamond(i + 2, j) &&
                board[i + 1][j] == s && board[i + 2][j] == s) return true;
            if (in_diamond(i + 1, j + 1) && in_diamond(i + 2, j + 2) &&
                board[i + 1][j + 1] == s && board[i + 2][j + 2] == s) return true;
            if (in_diamond(i + 1, j - 1) && in_diamond(i + 2, j - 2) &&
                board[i + 1][j - 1] == s && board[i + 2][j - 2] == s) return true;
        }
    }
    return false;
}

bool DiamondBoard::update_board(const Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char s = toupper(move.get_symbol());

    if (!in_diamond(r, c) || board[r][c] != '.') return false;
    if (s != 'X' && s != 'O') return false;

    board[r][c] = s;
    n_moves++;
    return true;
}

bool DiamondBoard::is_win(const Player<char>& player) const {
    return win_line(player.get_symbol());
}

bool DiamondBoard::is_draw(const Player<char>& player) const {
    return n_moves >= 13 && !is_win(player);
}

vector<Move<char>> DiamondBoard::get_valid_moves(char sym) const {
    vector<Move<char>> moves;
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++)
            if (in_diamond(i, j) && board[i][j] == '.')
                moves.push_back(Move<char>(i, j, sym));
    return moves;
}

array<shared_ptr<Player<char>>, 2> DiamondConsoleUI::setup_players() {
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

optional<Move<char>> DiamondConsoleUI::get_human_move(const Player<char>& player) {
    int r, c;
    cout << player.get_name() << " (" << player.get_symbol() << ") row col: ";
    if (!(cin >> r >> c)) {
        cin.clear();
        cin.ignore(10000, '\n');
        return nullopt;
    }
    return Move<char>(r, c, player.get_symbol());
}