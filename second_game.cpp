#include "FourInARow_Game.h"
#include <iostream>

using namespace std;
using namespace bgf;

FourInARowBoard::FourInARowBoard() : Board<char>(6, 7, '.') {}

bool FourInARowBoard::update_board(const Move<char>& move) {
    int col = move.get_y();
    if (col < 0 || col >= columns) return false;

    for (int r = rows - 1; r >= 0; r--) {
        if (board[r][col] == '.') {
            board[r][col] = move.get_symbol();
            n_moves++;
            return true;
        }
    }
    return false;
}

bool FourInARowBoard::is_win(const Player<char>& player) const {
    char s = player.get_symbol();

    for (int r = 0; r < rows; r++)
        for (int c = 0; c <= columns - 4; c++)
            if (board[r][c] == s && board[r][c + 1] == s && board[r][c + 2] == s && board[r][c + 3] == s)
                return true;

    for (int r = 0; r <= rows - 4; r++)
        for (int c = 0; c < columns; c++)
            if (board[r][c] == s && board[r + 1][c] == s && board[r + 2][c] == s && board[r + 3][c] == s)
                return true;

    for (int r = 0; r <= rows - 4; r++)
        for (int c = 0; c <= columns - 4; c++)
            if (board[r][c] == s && board[r + 1][c + 1] == s && board[r + 2][c + 2] == s && board[r + 3][c + 3] == s)
                return true;

    for (int r = 3; r < rows; r++)
        for (int c = 0; c <= columns - 4; c++)
            if (board[r][c] == s && board[r - 1][c + 1] == s && board[r - 2][c + 2] == s && board[r - 3][c + 3] == s)
                return true;

    return false;
}

bool FourInARowBoard::is_lose(const Player<char>& player) const {
    char opp = (player.get_symbol() == 'X') ? 'O' : 'X';
    Player<char> temp("opp", opp, PlayerType::HUMAN);
    return is_win(temp);
}

bool FourInARowBoard::is_draw(const Player<char>& player) const {
    return n_moves == rows * columns && !is_win(player) && !is_lose(player);
}

vector<Move<char>> FourInARowBoard::get_valid_moves(char sym) const {
    vector<Move<char>> moves;
    for (int c = 0; c < columns; c++) {
        for (int r = rows - 1; r >= 0; r--) {
            if (board[r][c] == '.') {
                moves.push_back(Move<char>(r, c, sym));
                break;
            }
        }
    }
    return moves;
}

array<shared_ptr<Player<char>>, 2> FourInARowConsoleUI::setup_players() {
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

optional<Move<char>> FourInARowConsoleUI::get_human_move(const Player<char>& player) {
    int col;
    cout << player.get_name() << " (" << player.get_symbol() << ") col (0-6): ";
    if (!(cin >> col)) {
        cin.clear();
        cin.ignore(10000, '\n');
        return nullopt;
    }
    return Move<char>(0, col, player.get_symbol());
}
