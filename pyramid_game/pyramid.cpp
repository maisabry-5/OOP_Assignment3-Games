#include "pyramid.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== PyramidBoard ====================

bool PyramidBoard::is_valid_cell(int row, int col) const {
    if (!in_bounds(row, col)) return false;
    if (row == 0) return col == 2;
    if (row == 1) return col >= 1 && col <= 3;
    return true;
}

PyramidBoard::PyramidBoard()
    : bgf::Board<char>(3, 5, BLOCKED) {
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 5; ++c)
            if (is_valid_cell(r, c)) board[r][c] = BLANK;
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!is_valid_cell(x, y) || board[x][y] != BLANK) return false;

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

bool PyramidBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!is_valid_cell(x, y) || board[x][y] == BLANK) return false;

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

// FIX: the old code used '=' (assignment) instead of '==' and modified the
// board inside a const function. Now it only compares.
bool PyramidBoard::has_win(char s) const {
    return
        // vertical
        (board[0][2] == s && board[1][2] == s && board[2][2] == s) ||
        // row 1
        (board[1][1] == s && board[1][2] == s && board[1][3] == s) ||
        // row 2 (three consecutive cells)
        (board[2][0] == s && board[2][1] == s && board[2][2] == s) ||
        (board[2][1] == s && board[2][2] == s && board[2][3] == s) ||
        (board[2][2] == s && board[2][3] == s && board[2][4] == s) ||
        // diagonals
        (board[0][2] == s && board[1][1] == s && board[2][0] == s) ||
        (board[0][2] == s && board[1][3] == s && board[2][4] == s);
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    return has_win(player.get_symbol());
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == TOTAL_CELLS && !is_win(player);
}

// FIX: was "PyramidBoard clone() const" (missing ::)
std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    return std::make_unique<PyramidBoard>(*this);
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(TOTAL_CELLS - n_moves);

    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < columns; ++c)
            if (is_valid_cell(r, c) && board[r][c] == BLANK)
                moves.emplace_back(r, c, symbol);
    return moves;
}

// ==================== PyramidAIPlayer (minimax) ====================

PyramidAIPlayer::PyramidAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI),
      opponent_symbol(symbol == 'X' ? 'O' : 'X') {
}

// Returns +10-depth if I win, depth-10 if the opponent wins, 0 for a draw.
int PyramidAIPlayer::minimax(PyramidBoard& b, bool my_turn, int depth) const {
    bgf::Player<char> me("me", symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp("opp", opponent_symbol, bgf::PlayerType::AI);

    if (b.is_win(me))  return 10 - depth;
    if (b.is_win(opp)) return depth - 10;
    if (b.is_draw(me)) return 0;

    char turn_symbol = my_turn ? symbol : opponent_symbol;
    int best = my_turn ? std::numeric_limits<int>::min()
                       : std::numeric_limits<int>::max();

    for (const auto& m : b.get_valid_moves(turn_symbol)) {
        b.update_board(m);
        int score = minimax(b, !my_turn, depth + 1);
        b.undo_move(m);
        best = my_turn ? std::max(best, score) : std::min(best, score);
    }
    return best;
}

std::optional<bgf::Move<char>> PyramidAIPlayer::choose_move() {
    const bgf::Board<char>* current = get_board_ptr();
    if (!current) return std::nullopt;

    auto copy = current->clone();
    auto* b = dynamic_cast<PyramidBoard*>(copy.get());
    if (!b) return std::nullopt;

    std::optional<bgf::Move<char>> best_move;
    int best_score = std::numeric_limits<int>::min();

    for (const auto& m : b->get_valid_moves(symbol)) {
        b->update_board(m);
        int score = minimax(*b, false, 1);
        b->undo_move(m);
        if (score > best_score) {
            best_score = score;
            best_move = m;
        }
    }
    return best_move;
}

// ==================== PyramidConsoleUI ====================

PyramidConsoleUI::PyramidConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::optional<bgf::Move<char>>
PyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int row, col;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row (0-2) and column (0-4): ";

    while (!(std::cin >> row >> col) || row < 0 || row > 2 || col < 0 || col > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row (0-2) and column (0-4): ";
    }
    return bgf::Move<char>(row, col, player.get_symbol());
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<PyramidAIPlayer>(name, symbol);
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

void play_pyramid() {
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
