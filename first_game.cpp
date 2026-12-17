#include "SUS_Game.h"
#include <iostream>
#include <cctype>

using namespace std;
using namespace bgf;

SUSBoard::SUSBoard() : Board<char>(3, 3, '.') {}

int SUSBoard::count_new_sus(int r, int c) const {
    int gained = 0;
    if (board[r][0] == 'S' && board[r][1] == 'U' && board[r][2] == 'S') gained++;
    if (board[0][c] == 'S' && board[1][c] == 'U' && board[2][c] == 'S') gained++;
    if (r == c && board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') gained++;
    if (r + c == 2 && board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S') gained++;
    return gained;
}

bool SUSBoard::update_board(const Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = toupper(move.get_symbol());

    if (!in_bounds(r, c) || board[r][c] != blank) return false;
    if (sym != 'S' && sym != 'U') return false;

    board[r][c] = sym;
    n_moves++;

    int pts = count_new_sus(r, c);
    if (n_moves % 2 == 1) p1_score += pts;
    else p2_score += pts;

    return true;
}

bool SUSBoard::is_win(const Player<char>& player) const {
    if (n_moves < 9) return false;
    if (player.get_symbol() == '1') return p1_score > p2_score;
    return p2_score > p1_score;
}

bool SUSBoard::is_lose(const Player<char>& player) const {
    if (n_moves < 9) return false;
    if (player.get_symbol() == '1') return p1_score < p2_score;
    return p2_score < p1_score;
}

bool SUSBoard::is_draw(const Player<char>& player) const {
    return (n_moves == 9 && p1_score == p2_score);
}

vector<Move<char>> SUSBoard::get_valid_moves(char sym) const {
    vector<Move<char>> moves;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == blank) {
                moves.push_back(Move<char>(i, j, 'S'));
                moves.push_back(Move<char>(i, j, 'U'));
            }
        }
    }
    return moves;
}

array<shared_ptr<Player<char>>, 2> SUSConsoleUI::setup_players() {
    string n1 = prompt_player_name("Player 1");
    PlayerType t1 = prompt_player_type("Player 1");
    string n2 = prompt_player_name("Player 2");
    PlayerType t2 = prompt_player_type("Player 2");

    auto p1 = (t1 == PlayerType::RANDOM)
        ? static_pointer_cast<Player<char>>(make_shared<RandomPlayer<char>>(n1, '1'))
        : make_shared<Player<char>>(n1, '1', t1);

    auto p2 = (t2 == PlayerType::RANDOM)
        ? static_pointer_cast<Player<char>>(make_shared<RandomPlayer<char>>(n2, '2'))
        : make_shared<Player<char>>(n2, '2', t2);

    return {p1, p2};
}

optional<Move<char>> SUSConsoleUI::get_human_move(const Player<char>& player) {
    int r, c;
    char ch;
    cout << player.get_name() << " enter row col and letter (S or U): ";
    if (!(cin >> r >> c >> ch)) {
        cin.clear();
        cin.ignore(10000, '\n');
        return nullopt;
    }
    return Move<char>(r, c, static_cast<char>(toupper(ch)));
}
