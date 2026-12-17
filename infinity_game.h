#pragma once
#include "BoardGame_Framework.h"
#include <deque>
#include <utility>
#include <vector>
#include <array>
#include <memory>
#include <optional>
#include <string>

using namespace std;
using namespace bgf;

class InfinityBoard : public Board<char> {
private:
    deque<pair<int, int>> move_history;

public:
    InfinityBoard();
    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_lose(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    vector<Move<char>> get_valid_moves(char sym) const override;
};

class InfinityConsoleUI : public ConsoleUI<char> {
public:
    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};
