#include "TicGame.h"
#include <algorithm>
#include <iostream>
#include <limits>

namespace {
    const int DIRS[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
    const int STEPS[4][2] = { {-1, 0}, {1, 0}, {0, -1}, {0, 1} };  
}


FourByFourBoard::FourByFourBoard()
    : bgf::Board<char>(4, 4, BLANK) {
    board[0][0] = 'O'; board[0][1] = 'X'; board[0][2] = 'O'; board[0][3] = 'X';
    board[3][0] = 'X'; board[3][1] = 'O'; board[3][2] = 'X'; board[3][3] = 'O';
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    int from_x = move.get_from_x().value();
    int from_y = move.get_from_y().value();
    int to_x = move.get_x();
    int to_y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y)) return false;
    if (board[from_x][from_y] != sym) return false;    
    if (board[to_x][to_y] != BLANK) return false;

    int dist = std::abs(from_x - to_x) + std::abs(from_y - to_y);
    if (dist != 1) return false;                       

    board[from_x][from_y] = BLANK;
    board[to_x][to_y] = sym;
    ++n_moves;
    return true;
}

bool FourByFourBoard::undo_move(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    int from_x = move.get_from_x().value();
    int from_y = move.get_from_y().value();
    int to_x = move.get_x();
    int to_y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y)) return false;
    if (board[to_x][to_y] != sym || board[from_x][from_y] != BLANK) return false;

    board[to_x][to_y] = BLANK;
    board[from_x][from_y] = sym;
    --n_moves;
    return true;
}

bool FourByFourBoard::has_win(char s) const {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            for (const auto& d : DIRS) {
                int er = r + 2 * d[0];
                int ec = c + 2 * d[1];
                if (!in_bounds(er, ec)) continue;
                if (board[r][c] == s &&
                    board[r + d[0]][c + d[1]] == s &&
                    board[er][ec] == s)
                    return true;
            }
        }
    }
    return false;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    return has_win(player.get_symbol());
}

bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    char me = player.get_symbol();
    if (has_win(me)) return false;
    char other = (me == 'X') ? 'O' : 'X';
    return n_moves >= MAX_MOVES || get_valid_moves(other).empty();
}

std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
    return std::make_unique<FourByFourBoard>(*this);
}

std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] != symbol) continue;
            for (const auto& s : STEPS) {
                int nr = r + s[0];
                int nc = c + s[1];
                if (in_bounds(nr, nc) && board[nr][nc] == BLANK)
                    moves.emplace_back(nr, nc, symbol, r, c);   
            }
        }
    }
    return moves;
}


// ==================== FourByFourConsoleUI ====================

FourByFourConsoleUI::FourByFourConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::optional<bgf::Move<char>>
FourByFourConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int fr, fc, tr, tc;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter: from_row from_col to_row to_col (0-3), e.g. 0 1 1 1: ";

    while (!(std::cin >> fr >> fc >> tr >> tc) ||
           fr < 0 || fr > 3 || fc < 0 || fc > 3 ||
           tr < 0 || tr > 3 || tc < 0 || tc > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter 4 numbers (0-3): from_row from_col to_row to_col: ";
    }
    return bgf::Move<char>(tr, tc, player.get_symbol(), fr, fc);
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

// ==================== Game entry ====================

void play_four_by_four() {
    auto ui = std::make_shared<FourByFourConsoleUI>();
    auto board = std::make_shared<FourByFourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
