#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

class NumericalBoard : public bgf::Board<int> {
private:
    std::vector<int> used;
    bool has_win_line() const;

public:
    NumericalBoard();
    bool update_board(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_lose(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;
    bool game_is_over(const bgf::Player<int>& player) const override;
};

class NumericalConsoleUI : public bgf::ConsoleUI<int> {
public:
    NumericalConsoleUI();
    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};
