#include "word_tic.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <unordered_set>

// ==================== WordDictionary ====================

namespace {
    std::unordered_set<std::string>& words() {
        static std::unordered_set<std::string> w;
        return w;
    }
}

bool WordDictionary::load(const std::string& path) {
    if (!words().empty()) return true;

    const std::string candidates[] = { path, "../" + path, "../../" + path };
    for (const auto& c : candidates) {
        std::ifstream in(c);
        if (!in) continue;

        std::string line;
        while (std::getline(in, line)) {
            std::string w;
            for (char ch : line) {
                if (std::isalpha(static_cast<unsigned char>(ch)))
                    w += static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
            }
            if (w.size() == 3) words().insert(w);
        }
        if (!words().empty()) return true;
    }
    return false;
}

bool WordDictionary::is_loaded() {
    return !words().empty();
}

bool WordDictionary::is_word(const std::string& w) {
    return words().count(w) > 0;
}

// ==================== XOBoard ====================

XOBoard::XOBoard()
    : bgf::Board<char>(SIZE, SIZE, BLANK) {
}

// هل في كلمة مكتملة بتمر بالخانة (x, y)؟
bool XOBoard::has_word_through(int x, int y) const {
    static const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };

    for (const auto& d : dirs) {
        for (int k = 0; k < 3; ++k) {
            int sx = x - k * d[0];
            int sy = y - k * d[1];
            int ex = sx + 2 * d[0];
            int ey = sy + 2 * d[1];
            if (!in_bounds(sx, sy) || !in_bounds(ex, ey)) continue;

            std::string w;
            bool full = true;
            for (int t = 0; t < 3; ++t) {
                char c = board[sx + t * d[0]][sy + t * d[1]];
                if (c == BLANK) { full = false; break; }
                w += c;
            }
            if (full && WordDictionary::is_word(w)) return true;
        }
    }
    return false;
}

bool XOBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if (winner != 0 || n_moves >= TOTAL_MOVES || !in_bounds(x, y) ||
        board[x][y] != BLANK || letter < 'A' || letter > 'Z') {
        return false;
    }

    board[x][y] = letter;

    // اللاعب الأول بيلعب الحركات الزوجية
    if (has_word_through(x, y)) {
        winner = (n_moves % 2 == 0) ? PLAYER1_ID : PLAYER2_ID;
        winning_move = n_moves;
    }
    ++n_moves;
    return true;
}

bool XOBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (n_moves == 0 || !in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    --n_moves;
    if (winning_move == n_moves) {
        winner = 0;
        winning_move = -1;
    }
    board[x][y] = BLANK;
    return true;
}

bool XOBoard::is_win(const bgf::Player<char>& player) const {
    return winner != 0 && winner == player.get_symbol();
}

bool XOBoard::is_lose(const bgf::Player<char>& player) const {
    return winner != 0 && winner != player.get_symbol();
}

bool XOBoard::is_draw(const bgf::Player<char>& player) const {
    return winner == 0 && n_moves >= TOTAL_MOVES;
}

std::unique_ptr<bgf::Board<char>> XOBoard::clone() const {
    return std::make_unique<XOBoard>(*this);
}

std::vector<bgf::Move<char>> XOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (winner != 0 || n_moves >= TOTAL_MOVES) return moves;
    moves.reserve(rows * columns - n_moves);

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);
    return moves;
}

// ==================== XORandomPlayer ====================

XORandomPlayer::XORandomPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::RANDOM) {
}

std::optional<bgf::Move<char>> XORandomPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    auto cells = board->get_valid_moves('A');
    if (cells.empty()) return std::nullopt;

    std::uniform_int_distribution<int> cell_dist(0, static_cast<int>(cells.size()) - 1);
    std::uniform_int_distribution<int> letter_dist(0, 25);

    const auto& cell = cells[cell_dist(rng)];
    return bgf::Move<char>(cell.get_x(), cell.get_y(), static_cast<char>('A' + letter_dist(rng)));
}

// ==================== XOConsoleUI ====================

XOConsoleUI::XOConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

void XOConsoleUI::attach_board(std::shared_ptr<const XOBoard> b) {
    board_ref = std::move(b);
}

bgf::PlayerType XOConsoleUI::prompt_type(const std::string& label) {
    std::cout << "Choose " << label << " type:\n"
        << "1. Human\n"
        << "2. Random Computer\n> ";
    int choice = 1;
    while (!(std::cin >> choice) || choice < 1 || choice > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid choice. Enter 1 or 2: ";
    }
    return (choice == 2) ? bgf::PlayerType::RANDOM : bgf::PlayerType::HUMAN;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> XOConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char id, int idx) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        names[idx] = name;
        bgf::PlayerType type = prompt_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<XORandomPlayer>(name, id);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, id, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player 1", XOBoard::PLAYER1_ID, 0),
        create_player("Player 2", XOBoard::PLAYER2_ID, 1)
    };
}

std::optional<bgf::Move<char>> XOConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;
    const int MAXC = XOBoard::SIZE - 1;

    std::cout << "\n" << player.get_name()
        << ", enter row, column (0 to " << MAXC << ") and a letter (e.g. 1 2 A): ";

    while (!(std::cin >> x >> y >> letter) ||
        x < 0 || x > MAXC || y < 0 || y > MAXC ||
        !std::isalpha(static_cast<unsigned char>(letter))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row, column (0 to " << MAXC << ") and a letter: ";
    }

    letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
    return bgf::Move<char>(x, y, letter);
}

void XOConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    bgf::ConsoleUI<char>::display_board_matrix(matrix);

    if (board_ref) {
        std::cout << "Moves left: " << board_ref->moves_left() << "\n";
    }
}