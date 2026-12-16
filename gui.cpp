#define UNICODE
#define _UNICODE
#include <windows.h>
#include <memory>
#include <array>
#include <vector>
#include <string>

#include "BoardGame_Framework.h"
#include "first_game.h"
#include "FourInARow_Game.h"
#include "Infinity_Game.h"

using namespace std;
using namespace bgf;

enum class GameKind { SUS_GAME, CONNECT4_GAME, INFINITY_GAME };

struct GuiState {
    GameKind kind = GameKind::SUS_GAME;
    shared_ptr<Board<char>> board;
    shared_ptr<ConsoleUI<char>> ui;
    array<shared_ptr<Player<char>>, 2> players;
    unique_ptr<GameEngine<char>> engine;
    vector<HWND> cell_buttons;
    HWND status_label = nullptr;
    int rows = 3;
    int cols = 3;
    bool game_over = false;
};

static GuiState g_state;

constexpr int ID_COMBO_GAME = 101;
constexpr int ID_BTN_NEW    = 102;
constexpr int ID_BTN_AI     = 103;
constexpr int ID_CELL_BASE  = 1000;

wstring to_w(const string& s) {
    return wstring(s.begin(), s.end());
}

void destroy_cells(HWND hwnd) {
    for (HWND btn : g_state.cell_buttons) {
        if (IsWindow(btn)) DestroyWindow(btn);
    }
    g_state.cell_buttons.clear();
}

void refresh_ui() {
    if (!g_state.board || !g_state.engine) return;
    auto grid = g_state.board->get_board_copy();
    for (int r = 0; r < g_state.rows; r++) {
        for (int c = 0; c < g_state.cols; c++) {
            int idx = r * g_state.cols + c;
            char ch = grid[r][c];
            wstring txt = (ch == '.' || ch == ' ') ? L"" : wstring(1, (wchar_t)ch);
            SetWindowTextW(g_state.cell_buttons[idx], txt.c_str());
        }
    }

    auto cur = g_state.engine->get_current_player();
    wstring msg;
    if (g_state.game_over) {
        msg = L"Game Over! Click New Game to play again.";
    } else if (cur) {
        msg = L"Turn: " + to_w(cur->get_name()) + L" (" + wchar_t(cur->get_symbol()) + L")";
    }
    SetWindowTextW(g_state.status_label, msg.c_str());
}

void build_grid(HWND hwnd) {
    destroy_cells(hwnd);
    int start_x = 30;
    int start_y = 95;
    int cell_w = (g_state.cols > 5) ? 65 : 95;
    int cell_h = (g_state.rows > 5) ? 60 : 95;

    for (int r = 0; r < g_state.rows; r++) {
        for (int c = 0; c < g_state.cols; c++) {
            int id = ID_CELL_BASE + r * g_state.cols + c;
            HWND btn = CreateWindowW(
                L"BUTTON", L"",
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                start_x + c * (cell_w + 6),
                start_y + r * (cell_h + 6),
                cell_w, cell_h,
                hwnd, (HMENU)(INT_PTR)id,
                GetModuleHandleW(nullptr), nullptr
            );
            g_state.cell_buttons.push_back(btn);
        }
    }
}

void start_game(HWND hwnd, GameKind kind) {
    g_state.kind = kind;
    g_state.game_over = false;

    auto p1 = make_shared<Player<char>>("Player 1", 'X', PlayerType::HUMAN);
    auto p2 = make_shared<Player<char>>("Player 2", 'O', PlayerType::HUMAN);
    g_state.players = {p1, p2};

    if (kind == GameKind::SUS_GAME) {
        g_state.board = make_shared<SUSBoard>();
        g_state.ui = make_shared<SUSConsoleUI>();
        g_state.rows = 3;
        g_state.cols = 3;
    } else if (kind == GameKind::CONNECT4_GAME) {
        g_state.board = make_shared<FourInARowBoard>();
        g_state.ui = make_shared<FourInARowConsoleUI>();
        g_state.rows = 6;
        g_state.cols = 7;
    } else {
        g_state.board = make_shared<InfinityBoard>();
        g_state.ui = make_shared<InfinityConsoleUI>();
        g_state.rows = 3;
        g_state.cols = 3;
    }

    g_state.engine = make_unique<GameEngine<char>>(g_state.board, g_state.players, g_state.ui);
    build_grid(hwnd);
    refresh_ui();
}

void check_end_state(HWND hwnd) {
    if (!g_state.engine) return;
    if (g_state.engine->is_game_over()) {
        g_state.game_over = true;
        refresh_ui();
        MessageBoxW(hwnd, L"Match finished!", L"Result", MB_OK | MB_ICONINFORMATION);
    }
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        HWND combo = CreateWindowW(
            L"COMBOBOX", nullptr,
            WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST,
            30, 20, 220, 150,
            hwnd, (HMENU)ID_COMBO_GAME, GetModuleHandleW(nullptr), nullptr
        );
        SendMessageW(combo, CB_ADDSTRING, 0, (LPARAM)L"SUS (3x3)");
        SendMessageW(combo, CB_ADDSTRING, 0, (LPARAM)L"Four-in-a-row (6x7)");
        SendMessageW(combo, CB_ADDSTRING, 0, (LPARAM)L"Infinity Tic-Tac-Toe (3x3)");
        SendMessageW(combo, CB_SETCURSEL, 0, 0);

        CreateWindowW(
            L"BUTTON", L"New Game",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            265, 20, 110, 28,
            hwnd, (HMENU)ID_BTN_NEW, GetModuleHandleW(nullptr), nullptr
        );

        CreateWindowW(
            L"BUTTON", L"AI Step",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            385, 20, 95, 28,
            hwnd, (HMENU)ID_BTN_AI, GetModuleHandleW(nullptr), nullptr
        );

        g_state.status_label = CreateWindowW(
            L"STATIC", L"",
            WS_CHILD | WS_VISIBLE,
            30, 58, 520, 25,
            hwnd, nullptr, GetModuleHandleW(nullptr), nullptr
        );

        start_game(hwnd, GameKind::SUS_GAME);
        return 0;
    }

    case WM_COMMAND: {
        int id = LOWORD(wParam);
        int code = HIWORD(wParam);

        if (id == ID_COMBO_GAME && code == CBN_SELCHANGE) {
            int sel = (int)SendMessageW((HWND)lParam, CB_GETCURSEL, 0, 0);
            if (sel == 0) start_game(hwnd, GameKind::SUS_GAME);
            else if (sel == 1) start_game(hwnd, GameKind::CONNECT4_GAME);
            else if (sel == 2) start_game(hwnd, GameKind::INFINITY_GAME);
            return 0;
        }

        if (id == ID_BTN_NEW) {
            int sel = (int)SendMessageW(GetDlgItem(hwnd, ID_COMBO_GAME), CB_GETCURSEL, 0, 0);
            if (sel == 0) start_game(hwnd, GameKind::SUS_GAME);
            else if (sel == 1) start_game(hwnd, GameKind::CONNECT4_GAME);
            else if (sel == 2) start_game(hwnd, GameKind::INFINITY_GAME);
            return 0;
        }

        if (id == ID_BTN_AI && !g_state.game_over && g_state.engine) {
            g_state.engine->step_ai();
            refresh_ui();
            check_end_state(hwnd);
            return 0;
        }

        if (id >= ID_CELL_BASE && !g_state.game_over && g_state.engine) {
            int idx = id - ID_CELL_BASE;
            int r = idx / g_state.cols;
            int c = idx % g_state.cols;
            auto cur = g_state.engine->get_current_player();
            if (cur) {
                int move_r = (g_state.kind == GameKind::CONNECT4_GAME) ? 0 : r;
                Move<char> mv(move_r, c, cur->get_symbol());
                if (g_state.engine->submit_move(mv)) {
                    refresh_ui();
                    check_end_state(hwnd);
                }
            }
            return 0;
        }
        break;
    }

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow) {
    const wchar_t CLASS_NAME[] = L"BoardGamesGuiWindow";

    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    RegisterClassW(&wc);

    HWND hwnd = CreateWindowExW(
        0, CLASS_NAME, L"Board Games GUI",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 600, 560,
        nullptr, nullptr, hInstance, nullptr
    );

    ShowWindow(hwnd, nCmdShow);

    MSG msg = {};
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return 0;
}
