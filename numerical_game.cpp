#include "numerical_game.h"
#include <iostream>
#include <string>

NumericalBoard::NumericalBoard() : bgf::Board<int>(3, 3, 0) {}

bool NumericalBoard::has_win_line() const {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] && board[i][1] && board[i][2] &&
            board[i][0] + board[i][1] + board[i][2] == 15) {
            return true;
        }
        if (board[0][i] && board[1][i] && board[2][i] &&
            board[0][i] + board[1][i] + board[2][i] == 15) {
            return true;
        }
    }
    if (board[0][0] && board[1][1] && board[2][2] &&
        board[0][0] + board[1][1] + board[2][2] == 15) {
        return true;
    }
    if (board[0][2] && board[1][1] && board[2][0] &&
        board[0][2] + board[1][1] + board[2][0] == 15) {
        return true;
    }
    return false;
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int r = move.get_x();
    int c = move.get_y();
    int num = move.get_symbol();

    if (r < 0 || r >= 3 || c < 0 || c >= 3) return false;
    if (board[r][c] != 0) return false;
    if (num < 1 || num > 9) return false;

    if (n_moves % 2 == 0) {
        if (num % 2 == 0) return false;
    } else {
        if (num % 2 != 0) return false;
    }

    for (int x : used) {
        if (x == num) return false;
    }

    board[r][c] = num;
    used.push_back(num);
    n_moves++;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>&) const {
    return has_win_line();
}

bool NumericalBoard::is_lose(const bgf::Player<int>&) const {
    return false;
}

bool NumericalBoard::is_draw(const bgf::Player<int>&) const {
    return (n_moves == 9 && !has_win_line());
}

bool NumericalBoard::game_is_over(const bgf::Player<int>& player) const {
    return is_win(player) || is_lose(player) || is_draw(player);
}

NumericalConsoleUI::NumericalConsoleUI() : bgf::ConsoleUI<int>(3) {}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    std::string name1 = prompt_player_name("Player 1 (Odd: 1,3,5,7,9)");
    std::string name2 = prompt_player_name("Player 2 (Even: 2,4,6,8)");

    auto p1 = std::make_shared<bgf::Player<int>>(name1, 1, bgf::PlayerType::HUMAN);
    auto p2 = std::make_shared<bgf::Player<int>>(name2, 2, bgf::PlayerType::HUMAN);

    return {p1, p2};
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int r, c, num;
    std::cout << player.get_name() << " - enter row (0-2), col (0-2), and number: ";
    if (!(std::cin >> r >> c >> num)) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        return std::nullopt;
    }
    return bgf::Move<int>(r, c, num);
}
