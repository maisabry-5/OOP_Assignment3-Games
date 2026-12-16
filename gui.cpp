#define UNICODE
#define _UNICODE
#include <windows.h>
#include <array>
#include <memory>
#include <string>
#include <vector>

#include "BoardGame_Framework.h"
#include "first_game.h"
#include "second_game.h"
#include "numerical_game.h"
#include "infinity_game.h"
#include "Diamond_Game.h"
#include "Misere_Game.h"
#include "memory_game.h"

using namespace std;
using namespace bgf;

namespace {

constexpr int IDC_GAME_COMBO = 101;
constexpr int IDC_P1_TYPE_COMBO = 102;
constexpr int IDC_P2_TYPE_COMBO = 103;
constexpr int IDC_NUM_COMBO = 104;
constexpr int IDC_NEW_GAME_BTN = 105;
constexpr int IDC_STATUS_LABEL = 106;
constexpr int IDC_CELL_BASE = 200;

wstring to_w(const string& s) {
    if (s.empty()) return L"";
    int len = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, nullptr, 0);
    if (len <= 0) return wstring(s.begin(), s.end());
    wstring out(static_cast<size_t>(len), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, &out[0], len);
    if (!out.empty() && out.back() == L'\0') out.pop_back();
    return out;
}

PlayerType combo_to_type(HWND combo) {
    int sel = static_cast<int>(SendMessageW(combo, CB_GETCURSEL, 0, 0));
    return (sel == 1) ? PlayerType::RANDOM : PlayerType::HUMAN;
}

struct IGuiGame {
    virtual ~IGuiGame() = default;
    virtual int rows() const = 0;
    virtual int cols() const = 0;
    virtual vector<wstring> cell_texts() const = 0;
    virtual bool is_in_progress() const = 0;
    virtual wstring status_text() const = 0;
    virtual bool is_human_turn() const = 0;
    virtual bool submit_human_click(int r, int c, int num_val) = 0;
    virtual bool step_bot() = 0;
};

class CharGuiGame : public IGuiGame {
    shared_ptr<Board<char>> board;
    array<shared_ptr<Player<char>>, 2> players;
    GameEngine<char> engine;

    static shared_ptr<Player<char>> make_p(const string& name, char sym, PlayerType t) {
        if (t == PlayerType::RANDOM) return make_shared<RandomPlayer<char>>(name, sym);
        return make_shared<Player<char>>(name, sym, PlayerType::HUMAN);
    }

public:
    CharGuiGame(shared_ptr<Board<char>> b, char sym1, char sym2, PlayerType t1, PlayerType t2)
        : board(move(b)),
          players{ make_p("Player 1", sym1, t1), make_p("Player 2", sym2, t2) },
          engine(board, players, nullptr) {}

    int rows() const override { return board->get_rows(); }
    int cols() const override { return board->get_columns(); }

    vector<wstring> cell_texts() const override {
        auto mat = board->get_display_matrix();
        vector<wstring> out(static_cast<size_t>(rows() * cols()), L"");
        for (int r = 0; r < rows() && r < static_cast<int>(mat.size()); ++r) {
            for (int c = 0; c < cols() && c < static_cast<int>(mat[r].size()); ++c) {
                char ch = mat[r][c];
                if (ch != '.' && ch != ' ' && ch != '\0') {
                    out[static_cast<size_t>(r * cols() + c)] = wstring(1, static_cast<wchar_t>(ch));
                }
            }
        }
        return out;
    }

    bool is_in_progress() const override {
        return engine.get_status() == GameStatus::IN_PROGRESS;
    }

    wstring status_text() const override {
        if (engine.get_status() != GameStatus::IN_PROGRESS) {
            string msg = engine.get_status_message();
            return msg.empty() ? L"Game Over!" : to_w(msg);
        }
        const auto& cur = engine.get_current_player();
        return L"Turn: " + to_w(cur.get_name()) + L" (" + static_cast<wchar_t>(cur.get_symbol()) + L")";
    }

    bool is_human_turn() const override {
        return engine.get_current_player().get_type() == PlayerType::HUMAN;
    }

    bool submit_human_click(int r, int c, int) override {
        const auto& cur = engine.get_current_player();
        return engine.submit_move(Move<char>(r, c, cur.get_symbol()));
    }

    bool step_bot() override {
        return engine.step_ai();
    }
};

class IntNumericalGuiGame : public IGuiGame {
    shared_ptr<Board<int>> board;
    array<shared_ptr<Player<int>>, 2> players;
    GameEngine<int> engine;

    static shared_ptr<Player<int>> make_p(const string& name, int sym, PlayerType t) {
        if (t == PlayerType::RANDOM) return make_shared<RandomPlayer<int>>(name, sym);
        return make_shared<Player<int>>(name, sym, PlayerType::HUMAN);
    }

public:
    IntNumericalGuiGame(shared_ptr<Board<int>> b, PlayerType t1, PlayerType t2)
        : board(move(b)),
          players{ make_p("Player 1 (Odd)", 1, t1), make_p("Player 2 (Even)", 2, t2) },
          engine(board, players, nullptr) {}

    int rows() const override { return board->get_rows(); }
    int cols() const override { return board->get_columns(); }

    vector<wstring> cell_texts() const override {
        auto mat = board->get_display_matrix();
        vector<wstring> out(static_cast<size_t>(rows() * cols()), L"");
        for (int r = 0; r < rows() && r < static_cast<int>(mat.size()); ++r) {
            for (int c = 0; c < cols() && c < static_cast<int>(mat[r].size()); ++c) {
                int v = mat[r][c];
                if (v != 0) {
                    out[static_cast<size_t>(r * cols() + c)] = to_wstring(v);
                }
            }
        }
        return out;
    }

    bool is_in_progress() const override {
        return engine.get_status() == GameStatus::IN_PROGRESS;
    }

    wstring status_text() const override {
        if (engine.get_status() != GameStatus::IN_PROGRESS) {
            string msg = engine.get_status_message();
            return msg.empty() ? L"Game Over!" : to_w(msg);
        }
        const auto& cur = engine.get_current_player();
        wstring parity = (cur.get_symbol() == 1) ? L"Odd 1-9" : L"Even 2-8";
        return L"Turn: " + to_w(cur.get_name()) + L" [" + parity + L"]";
    }

    bool is_human_turn() const override {
        return engine.get_current_player().get_type() == PlayerType::HUMAN;
    }

    bool submit_human_click(int r, int c, int num_val) override {
        return engine.submit_move(Move<int>(r, c, num_val));
    }

    bool step_bot() override {
        return engine.step_ai();
    }
};

struct GuiState {
    unique_ptr<IGuiGame> game;
    int r_count = 3;
    int c_count = 3;

    HWND game_combo = nullptr;
    HWND p1_combo = nullptr;
    HWND p2_combo = nullptr;
    HWND num_combo = nullptr;
    HWND new_game_btn = nullptr;
    HWND status_label = nullptr;
    vector<HWND> cell_buttons;
};

GuiState g_state;

void destroy_cells() {
    for (HWND b : g_state.cell_buttons) {
        if (b && IsWindow(b)) DestroyWindow(b);
    }
    g_state.cell_buttons.clear();
}

void build_grid(HWND hwnd) {
    destroy_cells();
    if (!g_state.game) return;

    g_state.r_count = g_state.game->rows();
    g_state.c_count = g_state.game->cols();

    int start_x = 30;
    int start_y = 110;
    int cell_w = (g_state.c_count > 5) ? 62 : 86;
    int cell_h = (g_state.r_count > 5) ? 62 : 86;
    int gap = 6;

    for (int r = 0; r < g_state.r_count; ++r) {
        for (int c = 0; c < g_state.c_count; ++c) {
            int idx = r * g_state.c_count + c;
            int x = start_x + c * (cell_w + gap);
            int y = start_y + r * (cell_h + gap);

            HWND btn = CreateWindowW(
                L"BUTTON", L"",
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                x, y, cell_w, cell_h,
                hwnd,
                reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_CELL_BASE + idx)),
                GetModuleHandleW(nullptr),
                nullptr
            );
            g_state.cell_buttons.push_back(btn);
        }
    }
}

void refresh_ui() {
    if (!g_state.game) return;

    auto texts = g_state.game->cell_texts();
    for (int i = 0; i < static_cast<int>(g_state.cell_buttons.size()) && i < static_cast<int>(texts.size()); ++i) {
        SetWindowTextW(g_state.cell_buttons[i], texts[static_cast<size_t>(i)].c_str());
    }

    wstring st = g_state.game->status_text();
    SetWindowTextW(g_state.status_label, st.c_str());
}

void run_bots_until_human_or_end() {
    if (!g_state.game) return;
    while (g_state.game->is_in_progress() && !g_state.game->is_human_turn()) {
        if (!g_state.game->step_bot()) break;
    }
}

void start_new_game(HWND hwnd) {
    int idx = static_cast<int>(SendMessageW(g_state.game_combo, CB_GETCURSEL, 0, 0));
    if (idx < 0) idx = 0;

    PlayerType t1 = combo_to_type(g_state.p1_combo);
    PlayerType t2 = combo_to_type(g_state.p2_combo);

    switch (idx) {
        case 0:
            g_state.game = make_unique<CharGuiGame>(make_shared<SUSBoard>(), 'S', 'U', t1, t2);
            break;
        case 1:
            g_state.game = make_unique<CharGuiGame>(make_shared<FourInARowBoard>(), 'X', 'O', t1, t2);
            break;
        case 2:
            g_state.game = make_unique<IntNumericalGuiGame>(make_shared<NumericalBoard>(), t1, t2);
            break;
        case 3:
            g_state.game = make_unique<CharGuiGame>(make_shared<InfinityBoard>(), 'X', 'O', t1, t2);
            break;
        case 4:
            g_state.game = make_unique<CharGuiGame>(make_shared<DiamondBoard>(), 'X', 'O', t1, t2);
            break;
        case 5:
            g_state.game = make_unique<CharGuiGame>(make_shared<MisereBoard>(), 'X', 'O', t1, t2);
            break;
        case 6:
            g_state.game = make_unique<CharGuiGame>(make_shared<memoryBoard>(), 'X', 'O', t1, t2);
            break;
        default:
            g_state.game = make_unique<CharGuiGame>(make_shared<SUSBoard>(), 'S', 'U', t1, t2);
            break;
    }

    build_grid(hwnd);
    run_bots_until_human_or_end();
    refresh_ui();
}

int selected_number() {
    int sel = static_cast<int>(SendMessageW(g_state.num_combo, CB_GETCURSEL, 0, 0));
    if (sel < 0) return 1;
    return sel + 1;
}

void on_cell_click(int cell_idx) {
    if (!g_state.game || !g_state.game->is_in_progress()) return;
    if (!g_state.game->is_human_turn()) return;
    if (cell_idx < 0 || cell_idx >= g_state.r_count * g_state.c_count) return;

    int r = cell_idx / g_state.c_count;
    int c = cell_idx % g_state.c_count;

    if (!g_state.game->submit_human_click(r, c, selected_number())) {
        SetWindowTextW(g_state.status_label, L"Invalid move! Try another cell or number.");
        return;
    }

    run_bots_until_human_or_end();
    refresh_ui();
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE: {
            g_state.game_combo = CreateWindowW(
                L"COMBOBOX", L"",
                WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST,
                25, 18, 175, 220,
                hwnd, reinterpret_cast<HMENU>(IDC_GAME_COMBO),
                GetModuleHandleW(nullptr), nullptr
            );
            SendMessageW(g_state.game_combo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"1. SUS"));
            SendMessageW(g_state.game_combo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"2. Four-in-a-Row"));
            SendMessageW(g_state.game_combo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"3. Numerical"));
            SendMessageW(g_state.game_combo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"4. Infinity"));
            SendMessageW(g_state.game_combo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"5. Diamond"));
            SendMessageW(g_state.game_combo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"6. Misere"));
            SendMessageW(g_state.game_combo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"7. Memory"));
            SendMessageW(g_state.game_combo, CB_SETCURSEL, 0, 0);

            g_state.p1_combo = CreateWindowW(
                L"COMBOBOX", L"",
                WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST,
                208, 18, 110, 140,
                hwnd, reinterpret_cast<HMENU>(IDC_P1_TYPE_COMBO),
                GetModuleHandleW(nullptr), nullptr
            );
            SendMessageW(g_state.p1_combo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"P1: Human"));
            SendMessageW(g_state.p1_combo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"P1: Bot"));
            SendMessageW(g_state.p1_combo, CB_SETCURSEL, 0, 0);

            g_state.p2_combo = CreateWindowW(
                L"COMBOBOX", L"",
                WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST,
                326, 18, 110, 140,
                hwnd, reinterpret_cast<HMENU>(IDC_P2_TYPE_COMBO),
                GetModuleHandleW(nullptr), nullptr
            );
            SendMessageW(g_state.p2_combo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"P2: Human"));
            SendMessageW(g_state.p2_combo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"P2: Bot"));
            SendMessageW(g_state.p2_combo, CB_SETCURSEL, 0, 0);

            g_state.num_combo = CreateWindowW(
                L"COMBOBOX", L"",
                WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST,
                444, 18, 65, 220,
                hwnd, reinterpret_cast<HMENU>(IDC_NUM_COMBO),
                GetModuleHandleW(nullptr), nullptr
            );
            for (int n = 1; n <= 9; ++n) {
                wstring s = to_wstring(n);
                SendMessageW(g_state.num_combo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(s.c_str()));
            }
            SendMessageW(g_state.num_combo, CB_SETCURSEL, 0, 0);

            g_state.new_game_btn = CreateWindowW(
                L"BUTTON", L"New Game",
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                517, 18, 95, 26,
                hwnd, reinterpret_cast<HMENU>(IDC_NEW_GAME_BTN),
                GetModuleHandleW(nullptr), nullptr
            );

            g_state.status_label = CreateWindowW(
                L"STATIC", L"Ready",
                WS_CHILD | WS_VISIBLE,
                25, 62, 585, 30,
                hwnd, reinterpret_cast<HMENU>(IDC_STATUS_LABEL),
                GetModuleHandleW(nullptr), nullptr
            );

            start_new_game(hwnd);
            return 0;
        }

        case WM_COMMAND: {
            int id = LOWORD(wParam);
            if (id == IDC_NEW_GAME_BTN) {
                start_new_game(hwnd);
                return 0;
            }
            if (id >= IDC_CELL_BASE) {
                on_cell_click(id - IDC_CELL_BASE);
                return 0;
            }
            break;
        }

        case WM_DESTROY:
            destroy_cells();
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

} // namespace

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    WNDCLASSW wc{};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"OOPAllBoardGamesGui";
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);

    RegisterClassW(&wc);

    HWND hwnd = CreateWindowW(
        wc.lpszClassName,
        L"OOP Board Games - All 7 Games GUI",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 650, 560,
        nullptr, nullptr, hInstance, nullptr
    );

    if (!hwnd) return 0;

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return static_cast<int>(msg.wParam);
}
