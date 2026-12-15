#include "Diamond_Game.h"
#include <cctype>
#include <cmath>
#include <iostream>

using namespace std;
using namespace bgf;

namespace {
    // 0: horizontal, 1: vertical, 2: main diagonal, 3: anti-diagonal
    const int dir_r[4] = { 0, 1, 1, 1 };
    const int dir_c[4] = { 1, 0, 1, -1 };
}

DiamondBoard::DiamondBoard() : Board<char>(5, 5, ' ') {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (in_diamond(i, j))
                board[i][j] = '.';
        }
    }
}

bool DiamondBoard::in_diamond(int r, int c) const {
    return in_bounds(r, c) && (abs(r - 2) + abs(c - 2) <= 2);
}

bool DiamondBoard::has_line_in_dir(char s, int len, int dr, int dc) const {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (!in_diamond(i, j) || board[i][j] != s)
                continue;

            bool ok = true;
            for (int k = 1; k < len; k++) {
                int ni = i + dr * k;
                int nj = j + dc * k;
                if (!in_diamond(ni, nj) || board[ni][nj] != s) {
                    ok = false;
                    break;
                }
            }
            if (ok)
                return true;
        }
    }
    return false;
}

vector<int> DiamondBoard::get_dirs(char s, int len) const {
    vector<int> dirs;
    for (int d = 0; d < 4; d++) {
        if (has_line_in_dir(s, len, dir_r[d], dir_c[d]))
            dirs.push_back(d);
    }
    return dirs;
}

bool DiamondBoard::update_board(const Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char s = static_cast<char>(toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_diamond(r, c) || board[r][c] != '.')
        return false;
    if (s != 'X' && s != 'O')
        return false;

    board[r][c] = s;
    n_moves++;
    return true;
}

bool DiamondBoard::is_win(const Player<char>& player) const {
    char s = static_cast<char>(toupper(static_cast<unsigned char>(player.get_symbol())));
    vector<int> d3 = get_dirs(s, 3);
    vector<int> d4 = get_dirs(s, 4);

    for (int a : d3) {
        for (int b : d4) {
            if (a != b)
                return true;
        }
    }
    return false;
}

bool DiamondBoard::is_draw(const Player<char>& player) const {
    if (is_win(player))
        return false;

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (in_diamond(i, j) && board[i][j] == '.')
                return false;
        }
    }
    return true;
}

vector<Move<char>> DiamondBoard::get_valid_moves(char sym) const {
    vector<Move<char>> moves;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (in_diamond(i, j) && board[i][j] == '.')
                moves.emplace_back(i, j, sym);
        }
    }
    return moves;
}

array<shared_ptr<Player<char>>, 2> DiamondConsoleUI::setup_players() {
    string n1 = prompt_player_name("Player 1");
    PlayerType t1 = prompt_player_type("Player 1");
    string n2 = prompt_player_name("Player 2");
    PlayerType t2 = prompt_player_type("Player 2");

    shared_ptr<Player<char>> p1 =
        (t1 == PlayerType::RANDOM)
            ? static_pointer_cast<Player<char>>(make_shared<RandomPlayer<char>>(n1, 'X'))
            : make_shared<Player<char>>(n1, 'X', PlayerType::HUMAN);

    shared_ptr<Player<char>> p2 =
        (t2 == PlayerType::RANDOM)
            ? static_pointer_cast<Player<char>>(make_shared<RandomPlayer<char>>(n2, 'O'))
            : make_shared<Player<char>>(n2, 'O', PlayerType::HUMAN);

    return { p1, p2 };
}

optional<Move<char>> DiamondConsoleUI::get_human_move(const Player<char>& player) {
    int r, c;
    cout << player.get_name() << " (" << player.get_symbol() << ") row col (0-4): ";
    if (!(cin >> r >> c)) {
        cin.clear();
        cin.ignore(10000, '\n');
        return nullopt;
    }
    return Move<char>(r, c, player.get_symbol());
}
