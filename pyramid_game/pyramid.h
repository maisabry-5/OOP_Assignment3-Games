#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <random>
#include <string>
#include <vector>

// Pyramid Tic-Tac-Toe board (3 rows x 5 columns, only 9 playable cells):
//   row 0:  . . X . .        -> col 2
//   row 1:  . X X X .        -> cols 1..3
//   row 2:  X X X X X        -> cols 0..4
// Blocked cells are shown as '#'.
class PyramidBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr char BLOCKED = '#';
    static constexpr int TOTAL_CELLS = 9;

    bool is_valid_cell(int row, int col) const;
    bool has_win(char s) const;

public:
    PyramidBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// Smart player: full minimax search (the board has only 9 cells, so it is instant).
class PyramidAIPlayer : public bgf::Player<char> {
private:
    char opponent_symbol;
    int minimax(PyramidBoard& b, bool my_turn, int depth) const;

public:
    PyramidAIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class PyramidConsoleUI : public bgf::ConsoleUI<char> {
public:
    PyramidConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

// Runs one complete game in the console (called from main).
void play_pyramid();
