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
    // true لو الكلمة موجودة في القاموس
    // allow_reverse = true معناها نقبل الكلمة مقلوبة كمان
    static bool is_word(const std::string& w);
};

// ==================== XOBoard ====================
// لوحة 3x3: كل لاعب بيحط حرف في خانة فاضية.
// أول لاعب يكوّن كلمة صحيحة من 3 حروف (أفقي/رأسي/قطري) بيفوز فوراً.
// لو اللوحة اتملت من غير كلمة صحيحة -> تعادل.
class XOBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    char winner = 0;          // 0 = لسه مفيش فايز، أو PLAYER1_ID / PLAYER2_ID
    int  winning_move = -1;   // رقم الحركة اللي كوّنت الكلمة (عشان الـ undo)

    bool has_word_through(int x, int y) const;

public:
    static constexpr int SIZE = 3;
    static constexpr int TOTAL_MOVES = SIZE * SIZE;   // 9 حركات
    static constexpr char PLAYER1_ID = '1';
    static constexpr char PLAYER2_ID = '2';

    XOBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    char get_winner() const { return winner; }
    int  moves_left() const { return TOTAL_MOVES - n_moves; }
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