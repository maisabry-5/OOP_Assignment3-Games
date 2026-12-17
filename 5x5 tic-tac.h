#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <random>
#include <string>
#include <vector>

// ==================== WordDictionary ====================
// بيحمّل الكلمات من dic.txt (كلمات من 3 حروف)
class WordDictionary {
public:
    static bool load(const std::string& path);
    static bool is_loaded();
    // true لو الكلمة  موجودة في القاموس
    static bool is_word(const std::string& w);
};

// ==================== XOBoard ====================
// لوحة 5x5: كل لاعب بيحط حرف، ولما حرف يكمّل 3 حروف ورا بعض (أفقي/رأسي/قطري)
// بيكوّنوا كلمة موجودة في القاموس، اللاعب بياخد نقطة. اللعبة 24 حركة.
class XOBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    std::array<int, 2> scores{ 0, 0 };
    std::vector<int> gain_history;

    int words_through(int x, int y) const;

public:
    static constexpr int SIZE = 5;
    static constexpr int TOTAL_MOVES = 24;     // تفضل خانة واحدة فاضية
    static constexpr char PLAYER1_ID = '1';    // رموز بتحدد اللاعبين (الحروف بتتحط في الـ Move)
    static constexpr char PLAYER2_ID = '2';

    XOBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int get_score(char player_id) const;
    int last_gain() const;   // عدد الكلمات اللي اتكونت في آخر حركة
};

// ==================== Players ====================
class XORandomPlayer : public bgf::Player<char> {
private:
    std::mt19937 rng{ std::random_device{}() };

public:
    XORandomPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

// ==================== UI ====================
class XOConsoleUI : public bgf::ConsoleUI<char> {
private:
    std::shared_ptr<const XOBoard> board_ref;
    std::array<std::string, 2> names;
    bgf::PlayerType prompt_type(const std::string& label);

public:
    XOConsoleUI();

    void attach_board(std::shared_ptr<const XOBoard> b);

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
};
