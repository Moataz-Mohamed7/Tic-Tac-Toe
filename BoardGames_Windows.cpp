#define NOMINMAX
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#endif

#include <windows.h>
#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <fstream>
#include <memory>
#include <string>
#include <vector>

// Unchanged framework and all 12 game headers
#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "SUS_Game.h"
#include "numerical_tic_tac_toe.h"
#include "Five_Five_Tic_Tac_Toe.h"
#include "Word_Tic_Tac_Toe.h"
#include "memory_tic_tac_toe.h"
#include "4x4Tic-Tac-Toe.h"
#include "Pyramid_Tic-Tac-Toe.h"
#include "four_in_row.h"
#include "Infinity.h"
#include "misere.h"
#include "diamond.h"

// ==================== Theme Palette (Teal & Crisp White) ====================

constexpr COLORREF COL_TEAL_BG     = RGB(26, 163, 156);  // #1AA39C Main Canvas
constexpr COLORREF COL_TEAL_CARD   = RGB(21, 138, 132);  // #158A84 Button Fill
constexpr COLORREF COL_TEAL_HOVER  = RGB(34, 182, 174);  // #22B6AE Cell Hover
constexpr COLORREF COL_DARK_TEAL   = RGB(24, 74, 70);    // #184A46 Player 1 & Active State
constexpr COLORREF COL_WHITE       = RGB(255, 255, 255); // #FFFFFF Grid Lines & Player 2
constexpr COLORREF COL_MINT_TEXT   = RGB(218, 248, 245); // #DAF8F5 Subtitles & Hints
constexpr COLORREF COL_MUTED_FILL  = RGB(24, 148, 141);  // #18948D Disabled Fill
constexpr COLORREF COL_MUTED_TEXT  = RGB(145, 218, 213); // #91DAD5 Disabled Text

// ==================== Constants & Control IDs ====================

enum class GameId {
    NONE = 0,
    XO = 1,
    SUS = 2,
    NUMERICAL = 3,
    FIVE_FIVE = 4,
    WORD = 5,
    MEMORY = 6,
    FOUR_BY_FOUR = 7,
    PYRAMID = 8,
    FOUR_IN_ROW = 9,
    INFINITY_XO = 10,
    MISERE = 11,
    DIAMOND = 12
};

enum class PlayerChoice {
    HUMAN = 1,
    SMART_AI = 2,
    RANDOM_BOT = 3
};

constexpr int NUM_GAMES = 12;
constexpr int MAX_ROWS = 6;
constexpr int MAX_COLS = 7;

// Control IDs
constexpr int ID_MENU_GAME_BASE = 1000; // 1001..1012
constexpr int ID_BTN_BACK_MENU  = 2001;
constexpr int ID_BTN_RESTART    = 2002;

constexpr int ID_P1_HUMAN       = 2101;
constexpr int ID_P1_AI          = 2102;
constexpr int ID_P1_RAND        = 2103;

constexpr int ID_P2_HUMAN       = 2201;
constexpr int ID_P2_AI          = 2202;
constexpr int ID_P2_RAND        = 2203;

constexpr int ID_NUM_BTN_BASE   = 3000; // 3001..3009 (Numerical digits 1..9)
constexpr int ID_CHAR_BTN_BASE  = 3100; // 3100..3125 (Word letters A..Z)
constexpr int ID_CELL_BASE      = 4000; // 4000 + r * MAX_COLS + c

constexpr UINT_PTR IDT_AI_STEP  = 5001;

struct GameMeta {
    GameId id;
    const char* menuLabel;
    const char* title;
    const char* hint;
    bool hasSmartAI;
};

static const GameMeta kGames[NUM_GAMES] = {
    { GameId::XO,           "1. Classic X-O (3x3)",       "Classic X-O (3x3)",        "Align 3 of your symbols horizontally, vertically, or diagonally.", true  },
    { GameId::SUS,          "2. SUS Game (3x3)",          "SUS Game (3x3)",           "Form 'S-U-S' sequences to score points. Most points after 9 moves wins!", true  },
    { GameId::NUMERICAL,    "3. Numerical Tic-Tac-Toe",   "Numerical Tic-Tac-Toe",    "Pick an Odd (P1) or Even (P2) number below, then click a cell to sum 15.", false },
    { GameId::FIVE_FIVE,    "4. Five-Five Tic-Tac-Toe",   "Five-Five Tic-Tac-Toe",    "24 moves total on a 5x5 grid. Most 3-in-a-row sequences wins!", true  },
    { GameId::WORD,         "5. Word Tic-Tac-Toe (3x3)",  "Word Tic-Tac-Toe (3x3)",   "Pick a letter (A-Z) below or on keyboard, then click a cell to form a word.", true  },
    { GameId::MEMORY,       "6. Memory Tic-Tac-Toe (3x3)","Memory Tic-Tac-Toe (3x3)", "Align 3 of your symbols (X or O) horizontally, vertically, or diagonally.", false },
    { GameId::FOUR_BY_FOUR, "7. 4x4 Tic-Tac-Toe (Slide)", "4x4 Tic-Tac-Toe",          "Click one of your pieces to select it, then click an adjacent empty square.", true  },
    { GameId::PYRAMID,      "8. Pyramid Tic-Tac-Toe",     "Pyramid Tic-Tac-Toe",      "Align 3 symbols in a row, column, or diagonal on the pyramid board.", true  },
    { GameId::FOUR_IN_ROW,  "9. Four in a Row (6x7)",     "Four in a Row (6x7)",      "Click any column to drop your piece to the lowest row. Connect 4 to win!", true  },
    { GameId::INFINITY_XO,  "10. Infinity Tic-Tac-Toe",   "Infinity Tic-Tac-Toe",     "Only the last 6 moves stay on the board; older marks disappear!", true  },
    { GameId::MISERE,       "11. Misere Tic-Tac-Toe",     "Misere Tic-Tac-Toe",       "Reverse X-O: Avoid making 3 in a row! Completing 3 in a row LOSES.", false },
    { GameId::DIAMOND,      "12. Diamond Tic-Tac-Toe",    "Diamond Tic-Tac-Toe",      "Form BOTH a line of 3 AND a line of 4 in two different directions!", false }
};

// ==================== Global UI & Game State ====================

// Menu Controls
HWND g_menuTitle = nullptr;
HWND g_menuSubtitle = nullptr;
HWND g_menuFooter = nullptr;
HWND g_menuGameBtns[NUM_GAMES] = {};

// Game Header & Player Selector Controls
HWND g_btnBack = nullptr;
HWND g_btnRestart = nullptr;
HWND g_gameTitle = nullptr;

HWND g_p1Label = nullptr;
HWND g_btnP1Human = nullptr;
HWND g_btnP1AI = nullptr;
HWND g_btnP1Rand = nullptr;

HWND g_p2Label = nullptr;
HWND g_btnP2Human = nullptr;
HWND g_btnP2AI = nullptr;
HWND g_btnP2Rand = nullptr;

HWND g_gameHint = nullptr;
HWND g_statusText = nullptr;

// Extra Input Controls (Numerical & Word)
HWND g_numBtns[10] = {};   // 1..9
HWND g_charBtns[26] = {};  // 0..25 ('A'..'Z')

// Board Cell Buttons
HWND g_cells[MAX_ROWS][MAX_COLS] = {};

// Fonts & Brushes
HFONT g_fontTitle = nullptr;
HFONT g_fontSub = nullptr;
HFONT g_fontBtn = nullptr;
HFONT g_fontSmall = nullptr;
HFONT g_fontCell = nullptr;

HBRUSH g_brushTealBg = nullptr;
HBRUSH g_brushWhite = nullptr;

// Board Geometry for Grid Line Painting
int g_boardRows = 0;
int g_boardCols = 0;
int g_boardStartX = 0;
int g_boardStartY = 0;
int g_cellSize = 0;
int g_cellGap = 8;

// Active State
GameId g_activeGameId = GameId::NONE;
PlayerChoice g_p1Choice = PlayerChoice::HUMAN;
PlayerChoice g_p2Choice = PlayerChoice::SMART_AI;
bool g_aiThinking = false;

std::unique_ptr<bgf::GameEngine<char>> g_game;
std::shared_ptr<SUSBoard> g_susBoard;
std::shared_ptr<Five_FiveTactoe_board> g_fiveBoard;

// Auxiliary Gameplay State
int g_selectedNum = 1;
char g_selectedLetter = 'A';
int g_selRow = -1;
int g_selCol = -1;
int g_cellOwner[MAX_ROWS][MAX_COLS] = {}; // 1 = Player 1 (Dark Teal), 2 = Player 2 (White)

// Forward Declarations
void ShowMainMenu(HWND hwnd);
void SelectGame(HWND hwnd, GameId id);
void StartCurrentGame(HWND hwnd);
void UpdateScreen(HWND hwnd);
void ScheduleAIIfNeeded(HWND hwnd);

// ==================== Button Hover Subclassing ====================

LRESULT CALLBACK BtnHoverProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    WNDPROC origProc = reinterpret_cast<WNDPROC>(GetPropA(hwnd, "OrigProc"));
    if (msg == WM_MOUSEMOVE) {
        if (!GetPropA(hwnd, "IsHovered")) {
            SetPropA(hwnd, "IsHovered", reinterpret_cast<HANDLE>(1));
            TRACKMOUSEEVENT tme = { sizeof(TRACKMOUSEEVENT), TME_LEAVE, hwnd, 0 };
            TrackMouseEvent(&tme);
            InvalidateRect(hwnd, nullptr, FALSE);
        }
    } else if (msg == WM_MOUSELEAVE) {
        RemovePropA(hwnd, "IsHovered");
        InvalidateRect(hwnd, nullptr, FALSE);
    } else if (msg == WM_NCDESTROY) {
        RemovePropA(hwnd, "IsHovered");
        RemovePropA(hwnd, "OrigProc");
    }
    return origProc ? CallWindowProcA(origProc, hwnd, msg, wParam, lParam)
                    : DefWindowProcA(hwnd, msg, wParam, lParam);
}

void AttachHoverEffect(HWND btn) {
    if (!btn) return;
    WNDPROC orig = reinterpret_cast<WNDPROC>(
        SetWindowLongPtrA(btn, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(BtnHoverProc))
    );
    SetPropA(btn, "OrigProc", reinterpret_cast<HANDLE>(orig));
}

// ==================== Helper Functions ====================

const GameMeta* GetGameMeta(GameId id) {
    for (const auto& meta : kGames) {
        if (meta.id == id) return &meta;
    }
    return nullptr;
}

void GetPlayerRoleLabels(GameId id, std::string& p1Lbl, std::string& p2Lbl) {
    if (id == GameId::SUS) {
        p1Lbl = "Player 1 (S):";
        p2Lbl = "Player 2 (U):";
    } else if (id == GameId::NUMERICAL) {
        p1Lbl = "Player 1 (Odd):";
        p2Lbl = "Player 2 (Even):";
    } else if (id == GameId::WORD) {
        p1Lbl = "Player 1:";
        p2Lbl = "Player 2:";
    } else {
        p1Lbl = "Player 1 (X):";
        p2Lbl = "Player 2 (O):";
    }
}

void RefreshPlayerSelectorButtons(bool hasSmartAI) {
    EnableWindow(g_btnP1AI, hasSmartAI ? TRUE : FALSE);
    EnableWindow(g_btnP2AI, hasSmartAI ? TRUE : FALSE);

    HWND btns[] = {
        g_btnP1Human, g_btnP1AI, g_btnP1Rand,
        g_btnP2Human, g_btnP2AI, g_btnP2Rand
    };
    for (HWND b : btns) {
        if (b) InvalidateRect(b, nullptr, FALSE);
    }
}

void RecreateCellFont(int pixelHeight) {
    if (g_fontCell) {
        DeleteObject(g_fontCell);
        g_fontCell = nullptr;
    }
    g_fontCell = CreateFontA(
        pixelHeight, 0, 0, 0, FW_HEAVY, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, "Arial"
    );
    for (int r = 0; r < MAX_ROWS; ++r) {
        for (int c = 0; c < MAX_COLS; ++c) {
            SendMessageA(g_cells[r][c], WM_SETFONT, (WPARAM)g_fontCell, TRUE);
        }
    }
}

void EnsureDictionaryAvailable() {
    std::ifstream local("dic.txt");
    if (local.good()) return;

    std::vector<std::string> fallbackPaths = {
        "../dic.txt",
        "../../dic.txt",
        "extracted_games/dic.txt"
    };

    char exePath[MAX_PATH] = {};
    if (GetModuleFileNameA(nullptr, exePath, MAX_PATH) > 0) {
        std::string dir(exePath);
        size_t pos = dir.find_last_of("\\/");
        if (pos != std::string::npos) {
            dir = dir.substr(0, pos + 1);
            fallbackPaths.insert(fallbackPaths.begin(), dir + "dic.txt");
            fallbackPaths.insert(fallbackPaths.begin() + 1, dir + "../dic.txt");
        }
    }

    for (const auto& path : fallbackPaths) {
        std::ifstream src(path, std::ios::binary);
        if (src.good()) {
            std::ofstream dst("dic.txt", std::ios::binary);
            if (dst.good()) {
                dst << src.rdbuf();
                return;
            }
        }
    }
}

void SetMenuControlsVisible(bool visible) {
    int cmd = visible ? SW_SHOW : SW_HIDE;
    ShowWindow(g_menuTitle, cmd);
    ShowWindow(g_menuSubtitle, cmd);
    ShowWindow(g_menuFooter, cmd);
    for (int i = 0; i < NUM_GAMES; ++i) {
        ShowWindow(g_menuGameBtns[i], cmd);
    }
}

void SetGameControlsVisible(bool visible) {
    int cmd = visible ? SW_SHOW : SW_HIDE;
    ShowWindow(g_btnBack, cmd);
    ShowWindow(g_btnRestart, cmd);
    ShowWindow(g_gameTitle, cmd);

    ShowWindow(g_p1Label, cmd);
    ShowWindow(g_btnP1Human, cmd);
    ShowWindow(g_btnP1AI, cmd);
    ShowWindow(g_btnP1Rand, cmd);

    ShowWindow(g_p2Label, cmd);
    ShowWindow(g_btnP2Human, cmd);
    ShowWindow(g_btnP2AI, cmd);
    ShowWindow(g_btnP2Rand, cmd);

    ShowWindow(g_gameHint, cmd);
    ShowWindow(g_statusText, cmd);

    if (!visible) {
        for (int n = 1; n <= 9; ++n) ShowWindow(g_numBtns[n], SW_HIDE);
        for (int i = 0; i < 26; ++i) ShowWindow(g_charBtns[i], SW_HIDE);
        for (int r = 0; r < MAX_ROWS; ++r) {
            for (int c = 0; c < MAX_COLS; ++c) {
                ShowWindow(g_cells[r][c], SW_HIDE);
            }
        }
    }
}

void LayoutBoardForGame(int rows, int cols) {
    if (rows <= 0 || cols <= 0) return;

    bool hasAuxBar = (g_activeGameId == GameId::NUMERICAL || g_activeGameId == GameId::WORD);
    const int areaX = 24;
    const int areaY = (g_activeGameId == GameId::WORD) ? 242 : (hasAuxBar ? 222 : 176);
    const int areaW = 496;
    const int areaH = (g_activeGameId == GameId::WORD) ? 414 : (hasAuxBar ? 434 : 480);

    int gap = (cols >= 6 || rows >= 5) ? 6 : 8;
    int cellW = (areaW - gap * (cols - 1)) / cols;
    int cellH = (areaH - gap * (rows - 1)) / rows;
    int cellSize = std::min(cellW, cellH);
    if (cellSize > 132) cellSize = 132;

    int totalW = cols * cellSize + (cols - 1) * gap;
    int totalH = rows * cellSize + (rows - 1) * gap;
    int startX = areaX + (areaW - totalW) / 2;
    int startY = areaY + (areaH - totalH) / 2;

    g_boardRows = rows;
    g_boardCols = cols;
    g_boardStartX = startX;
    g_boardStartY = startY;
    g_cellSize = cellSize;
    g_cellGap = gap;

    int fontHeight = std::max(22, (cellSize * 64) / 100);
    RecreateCellFont(fontHeight);

    for (int r = 0; r < MAX_ROWS; ++r) {
        for (int c = 0; c < MAX_COLS; ++c) {
            if (r < rows && c < cols) {
                int x = startX + c * (cellSize + gap);
                int y = startY + r * (cellSize + gap);
                MoveWindow(g_cells[r][c], x, y, cellSize, cellSize, TRUE);
                ShowWindow(g_cells[r][c], SW_SHOW);
            } else {
                ShowWindow(g_cells[r][c], SW_HIDE);
            }
        }
    }
}

void UpdateAuxiliaryInputs(bool isOver) {
    // 1. Numerical Tic-Tac-Toe digit buttons (1..9)
    if (g_activeGameId == GameId::NUMERICAL) {
        const auto& mat = g_game->get_board().get_board_matrix();
        bool used[10] = {};
        for (const auto& row : mat) {
            for (char ch : row) {
                if (ch >= '1' && ch <= '9') used[ch - '0'] = true;
            }
        }

        char curSym = g_game->get_current_player().get_symbol();
        bool needOdd = (curSym == '1');
        bool humanTurn = (!isOver && !g_aiThinking && g_game->get_current_player().get_type() == bgf::PlayerType::HUMAN);

        if (g_selectedNum < 1 || g_selectedNum > 9 || used[g_selectedNum] || ((g_selectedNum % 2 == 1) != needOdd)) {
            g_selectedNum = 0;
            for (int n = 1; n <= 9; ++n) {
                if (!used[n] && ((n % 2 == 1) == needOdd)) {
                    g_selectedNum = n;
                    break;
                }
            }
        }

        for (int n = 1; n <= 9; ++n) {
            bool validForTurn = humanTurn && !used[n] && ((n % 2 == 1) == needOdd);
            std::string lbl = std::to_string(n);
            SetWindowTextA(g_numBtns[n], lbl.c_str());
            EnableWindow(g_numBtns[n], validForTurn);
            ShowWindow(g_numBtns[n], SW_SHOW);
            InvalidateRect(g_numBtns[n], nullptr, FALSE);
        }
    } else {
        for (int n = 1; n <= 9; ++n) ShowWindow(g_numBtns[n], SW_HIDE);
    }

    // 2. Word Tic-Tac-Toe letter buttons (A..Z)
    if (g_activeGameId == GameId::WORD) {
        bool humanTurn = (!isOver && !g_aiThinking && g_game->get_current_player().get_type() == bgf::PlayerType::HUMAN);
        for (int i = 0; i < 26; ++i) {
            char ch = static_cast<char>('A' + i);
            std::string lbl(1, ch);
            SetWindowTextA(g_charBtns[i], lbl.c_str());
            EnableWindow(g_charBtns[i], humanTurn);
            ShowWindow(g_charBtns[i], SW_SHOW);
            InvalidateRect(g_charBtns[i], nullptr, FALSE);
        }
    } else {
        for (int i = 0; i < 26; ++i) ShowWindow(g_charBtns[i], SW_HIDE);
    }
}

// ==================== Player Factory ====================

std::shared_ptr<SUSPlayer> CreateSUSPlayer(int idx, PlayerChoice choice) {
    char sym = (idx == 0) ? 'S' : 'U';
    std::string tag = (idx == 0) ? "(S)" : "(U)";
    if (choice == PlayerChoice::HUMAN) {
        return std::make_shared<SUSPlayer>("Player " + std::to_string(idx + 1) + " " + tag, sym, bgf::PlayerType::HUMAN);
    }
    if (choice == PlayerChoice::SMART_AI) {
        return std::make_shared<SUSMinimaxPlayer>("Smart AI " + tag, sym);
    }
    return std::make_shared<SUSRandomPlayer>("Random Bot " + tag, sym);
}

std::shared_ptr<bgf::Player<char>> CreatePlayerForGame(GameId id, int idx, PlayerChoice choice) {
    std::string pNum = std::to_string(idx + 1);

    switch (id) {
    case GameId::XO: {
        char sym = (idx == 0) ? 'X' : 'O';
        std::string tag = (idx == 0) ? "(X)" : "(O)";
        if (choice == PlayerChoice::HUMAN)
            return std::make_shared<bgf::Player<char>>("Player " + pNum + " " + tag, sym, bgf::PlayerType::HUMAN);
        if (choice == PlayerChoice::SMART_AI)
            return std::make_shared<XOMinimaxPlayer>("Smart AI " + tag, sym);
        return std::make_shared<bgf::RandomPlayer<char>>("Random Bot " + tag, sym);
    }
    case GameId::NUMERICAL: {
        char sym = (idx == 0) ? '1' : '2';
        std::string tag = (idx == 0) ? "(Odd)" : "(Even)";
        if (choice == PlayerChoice::HUMAN)
            return std::make_shared<bgf::Player<char>>("Player " + pNum + " " + tag, sym, bgf::PlayerType::HUMAN);
        return std::make_shared<bgf::RandomPlayer<char>>("Random Bot " + tag, sym);
    }
    case GameId::FIVE_FIVE: {
        char sym = (idx == 0) ? 'X' : 'O';
        std::string tag = (idx == 0) ? "(X)" : "(O)";
        if (choice == PlayerChoice::HUMAN)
            return std::make_shared<bgf::Player<char>>("Player " + pNum + " " + tag, sym, bgf::PlayerType::HUMAN);
        if (choice == PlayerChoice::SMART_AI)
            return std::make_shared<FiveMinimaxPlayer>("Smart AI " + tag, sym);
        return std::make_shared<bgf::RandomPlayer<char>>("Random Bot " + tag, sym);
    }
    case GameId::WORD: {
        char sym = (idx == 0) ? 'X' : 'O';
        if (choice == PlayerChoice::HUMAN)
            return std::make_shared<bgf::Player<char>>("Player " + pNum, sym, bgf::PlayerType::HUMAN);
        if (choice == PlayerChoice::SMART_AI)
            return std::make_shared<WordSmartPlayer>("Smart AI " + pNum, sym);
        return std::make_shared<bgf::RandomPlayer<char>>("Random Bot " + pNum, sym);
    }
    case GameId::MEMORY: {
        char sym = (idx == 0) ? 'X' : 'O';
        std::string tag = (idx == 0) ? "(X)" : "(O)";
        if (choice == PlayerChoice::HUMAN)
            return std::make_shared<bgf::Player<char>>("Player " + pNum + " " + tag, sym, bgf::PlayerType::HUMAN);
        return std::make_shared<bgf::RandomPlayer<char>>("Random Bot " + tag, sym);
    }
    case GameId::FOUR_BY_FOUR: {
        char sym = (idx == 0) ? 'X' : 'O';
        std::string tag = (idx == 0) ? "(X)" : "(O)";
        if (choice == PlayerChoice::HUMAN)
            return std::make_shared<bgf::Player<char>>("Player " + pNum + " " + tag, sym, bgf::PlayerType::HUMAN);
        if (choice == PlayerChoice::SMART_AI)
            return std::make_shared<Board4x4MinimaxPlayer>("Smart AI " + tag, sym, 5);
        return std::make_shared<bgf::RandomPlayer<char>>("Random Bot " + tag, sym);
    }
    case GameId::PYRAMID: {
        char sym = (idx == 0) ? 'X' : 'O';
        std::string tag = (idx == 0) ? "(X)" : "(O)";
        if (choice == PlayerChoice::HUMAN)
            return std::make_shared<bgf::Player<char>>("Player " + pNum + " " + tag, sym, bgf::PlayerType::HUMAN);
        if (choice == PlayerChoice::SMART_AI)
            return std::make_shared<BoardPyramidMinimaxPlayer>("Smart AI " + tag, sym, 9);
        return std::make_shared<bgf::RandomPlayer<char>>("Random Bot " + tag, sym);
    }
    case GameId::FOUR_IN_ROW: {
        char sym = (idx == 0) ? 'X' : 'O';
        std::string tag = (idx == 0) ? "(X)" : "(O)";
        if (choice == PlayerChoice::HUMAN)
            return std::make_shared<four_in_row_Player>("Player " + pNum + " " + tag, sym, bgf::PlayerType::HUMAN);
        if (choice == PlayerChoice::SMART_AI)
            return std::make_shared<four_in_row_MinimaxPlayer>("Smart AI " + tag, sym);
        return std::make_shared<bgf::RandomPlayer<char>>("Random Bot " + tag, sym);
    }
    case GameId::INFINITY_XO: {
        char sym = (idx == 0) ? 'X' : 'O';
        std::string tag = (idx == 0) ? "(X)" : "(O)";
        if (choice == PlayerChoice::HUMAN)
            return std::make_shared<bgf::Player<char>>("Player " + pNum + " " + tag, sym, bgf::PlayerType::HUMAN);
        if (choice == PlayerChoice::SMART_AI)
            return std::make_shared<infinityMinimaxPlayer>("Smart AI " + tag, sym);
        return std::make_shared<bgf::RandomPlayer<char>>("Random Bot " + tag, sym);
    }
    case GameId::MISERE: {
        char sym = (idx == 0) ? 'X' : 'O';
        std::string tag = (idx == 0) ? "(X)" : "(O)";
        if (choice == PlayerChoice::HUMAN)
            return std::make_shared<bgf::Player<char>>("Player " + pNum + " " + tag, sym, bgf::PlayerType::HUMAN);
        return std::make_shared<bgf::RandomPlayer<char>>("Random Bot " + tag, sym);
    }
    case GameId::DIAMOND: {
        char sym = (idx == 0) ? 'X' : 'O';
        std::string tag = (idx == 0) ? "(X)" : "(O)";
        if (choice == PlayerChoice::HUMAN)
            return std::make_shared<bgf::Player<char>>("Player " + pNum + " " + tag, sym, bgf::PlayerType::HUMAN);
        return std::make_shared<bgf::RandomPlayer<char>>("Random Bot " + tag, sym);
    }
    default:
        return nullptr;
    }
}

// ==================== Screen State Transitions ====================

void ShowMainMenu(HWND hwnd) {
    KillTimer(hwnd, IDT_AI_STEP);
    g_aiThinking = false;
    g_activeGameId = GameId::NONE;
    g_game.reset();
    g_susBoard.reset();
    g_fiveBoard.reset();
    g_selRow = -1;
    g_selCol = -1;
    g_boardRows = 0;
    g_boardCols = 0;

    SetGameControlsVisible(false);
    SetMenuControlsVisible(true);
    SetWindowTextA(hwnd, "Board Games Collection - Main Menu");
    InvalidateRect(hwnd, nullptr, TRUE);
}

void SelectGame(HWND hwnd, GameId id) {
    const GameMeta* meta = GetGameMeta(id);
    if (!meta) return;

    g_activeGameId = id;
    if (!meta->hasSmartAI) {
        if (g_p1Choice == PlayerChoice::SMART_AI) g_p1Choice = PlayerChoice::RANDOM_BOT;
        if (g_p2Choice == PlayerChoice::SMART_AI) g_p2Choice = PlayerChoice::RANDOM_BOT;
    }

    std::string p1Lbl, p2Lbl;
    GetPlayerRoleLabels(id, p1Lbl, p2Lbl);
    SetWindowTextA(g_p1Label, p1Lbl.c_str());
    SetWindowTextA(g_p2Label, p2Lbl.c_str());

    SetMenuControlsVisible(false);
    SetGameControlsVisible(true);

    SetWindowTextA(hwnd, meta->title);
    SetWindowTextA(g_gameTitle, meta->title);
    SetWindowTextA(g_gameHint, meta->hint);
    RefreshPlayerSelectorButtons(meta->hasSmartAI);

    StartCurrentGame(hwnd);
}

void StartCurrentGame(HWND hwnd) {
    const GameMeta* meta = GetGameMeta(g_activeGameId);
    if (!meta) return;

    KillTimer(hwnd, IDT_AI_STEP);
    g_aiThinking = false;

    if (!meta->hasSmartAI) {
        if (g_p1Choice == PlayerChoice::SMART_AI) g_p1Choice = PlayerChoice::RANDOM_BOT;
        if (g_p2Choice == PlayerChoice::SMART_AI) g_p2Choice = PlayerChoice::RANDOM_BOT;
    }
    RefreshPlayerSelectorButtons(meta->hasSmartAI);

    g_susBoard.reset();
    g_fiveBoard.reset();
    g_selRow = -1;
    g_selCol = -1;
    g_selectedNum = 1;
    g_selectedLetter = 'A';
    for (int r = 0; r < MAX_ROWS; ++r) {
        for (int c = 0; c < MAX_COLS; ++c) {
            g_cellOwner[r][c] = 0;
        }
    }

    std::shared_ptr<bgf::Board<char>> board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    try {
        switch (g_activeGameId) {
        case GameId::XO:           board = std::make_shared<XOBoard>(); break;
        case GameId::NUMERICAL:    board = std::make_shared<numerical_tic_tac_toe>(); break;
        case GameId::FIVE_FIVE:
            g_fiveBoard = std::make_shared<Five_FiveTactoe_board>();
            board = g_fiveBoard;
            break;
        case GameId::WORD:
            EnsureDictionaryAvailable();
            board = std::make_shared<Word_TicTacToe_board>();
            break;
        case GameId::MEMORY:       board = std::make_shared<memory_tic>(); break;
        case GameId::FOUR_BY_FOUR: board = std::make_shared<Board4x4>(); break;
        case GameId::PYRAMID:      board = std::make_shared<BoardPyramid>(); break;
        case GameId::FOUR_IN_ROW:  board = std::make_shared<four_in_row_Board>(); break;
        case GameId::INFINITY_XO:  board = std::make_shared<infinityBoard>(); break;
        case GameId::MISERE:       board = std::make_shared<misere>(); break;
        case GameId::DIAMOND:      board = std::make_shared<diamond>(); break;
        case GameId::SUS: {
            g_susBoard = std::make_shared<SUSBoard>();
            board = g_susBoard;
            auto p1 = CreateSUSPlayer(0, g_p1Choice);
            auto p2 = CreateSUSPlayer(1, g_p2Choice);
            g_susBoard->set_players(p1.get(), p2.get());
            players = { p1, p2 };
            break;
        }
        default:
            return;
        }

        if (g_activeGameId != GameId::SUS) {
            players[0] = CreatePlayerForGame(g_activeGameId, 0, g_p1Choice);
            players[1] = CreatePlayerForGame(g_activeGameId, 1, g_p2Choice);
        }
    } catch (const std::exception& ex) {
        MessageBoxA(hwnd, ex.what(), "Error Starting Game", MB_OK | MB_ICONERROR);
        ShowMainMenu(hwnd);
        return;
    }

    g_game = std::make_unique<bgf::GameEngine<char>>(board, players, nullptr);
    LayoutBoardForGame(board->get_rows(), board->get_columns());
    InvalidateRect(hwnd, nullptr, TRUE);
    UpdateScreen(hwnd);
}

// ==================== Screen Rendering & AI Scheduler ====================

void UpdateScreen(HWND hwnd) {
    if (!g_game) return;

    const auto& brd = g_game->get_board();
    bool isOver = (g_game->get_status() != bgf::GameStatus::IN_PROGRESS);
    bool isAITurn = (!isOver && g_game->get_current_player().get_type() != bgf::PlayerType::HUMAN);

    // Show actual X and O symbols on the GUI board for Memory Tic-Tac-Toe
    const auto matrix = (g_activeGameId == GameId::MEMORY)
        ? brd.get_board_matrix()
        : brd.get_display_matrix();

    int rows = brd.get_rows();
    int cols = brd.get_columns();

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            char ch = matrix[r][c];

            if ((g_activeGameId == GameId::PYRAMID && ch == '#') ||
                (g_activeGameId == GameId::DIAMOND && ch == '@')) {
                ShowWindow(g_cells[r][c], SW_HIDE);
                continue;
            }

            ShowWindow(g_cells[r][c], SW_SHOW);

            std::string label;
            if (g_activeGameId == GameId::FOUR_BY_FOUR && !isOver && !isAITurn && g_selRow != -1) {
                if (r == g_selRow && c == g_selCol) {
                    label = std::string(1, ch);
                } else if (ch == ' ' && (std::abs(r - g_selRow) + std::abs(c - g_selCol) == 1)) {
                    label = "+";
                } else {
                    label = std::string(1, ch);
                }
            } else {
                label = std::string(1, ch);
            }

            SetWindowTextA(g_cells[r][c], label.c_str());
            EnableWindow(g_cells[r][c], !isOver);
            InvalidateRect(g_cells[r][c], nullptr, FALSE);
        }
    }

    UpdateAuxiliaryInputs(isOver);

    std::string statusLine;
    if (isOver) {
        statusLine = g_game->get_status_message();
    } else {
        const auto& cur = g_game->get_current_player();
        statusLine = "Turn: " + cur.get_name();
        if (isAITurn) {
            statusLine += "  |  Thinking...";
        } else if (g_activeGameId == GameId::NUMERICAL) {
            statusLine += (cur.get_symbol() == '1')
                ? ("  |  Selected Odd: " + std::to_string(g_selectedNum))
                : ("  |  Selected Even: " + std::to_string(g_selectedNum));
        } else if (g_activeGameId == GameId::WORD) {
            statusLine += std::string("  |  Selected Letter: ") + g_selectedLetter;
        } else if (g_activeGameId == GameId::FOUR_BY_FOUR) {
            statusLine += (g_selRow == -1)
                ? "  |  Select your piece"
                : "  |  Click '+' adjacent cell";
        }
    }

    if (g_activeGameId == GameId::SUS && g_susBoard && g_susBoard->get_playerS() && g_susBoard->get_playerU()) {
        statusLine += "   [S: " + std::to_string(g_susBoard->get_playerS()->get_points()) +
                      " | U: " + std::to_string(g_susBoard->get_playerU()->get_points()) + "]";
    } else if (g_activeGameId == GameId::FIVE_FIVE && g_fiveBoard) {
        statusLine += "   [3-in-row X: " + std::to_string(g_fiveBoard->countSequences('X')) +
                      " | O: " + std::to_string(g_fiveBoard->countSequences('O')) +
                      " | " + std::to_string(g_fiveBoard->get_n_moves()) + "/24]";
    }

    SetWindowTextA(g_statusText, statusLine.c_str());

    if (isOver) {
        KillTimer(hwnd, IDT_AI_STEP);
        g_aiThinking = false;
        MessageBoxA(hwnd, statusLine.c_str(), "Game Over", MB_OK | MB_ICONINFORMATION);
    } else {
        ScheduleAIIfNeeded(hwnd);
    }
}

void ScheduleAIIfNeeded(HWND hwnd) {
    if (!g_game || g_game->get_status() != bgf::GameStatus::IN_PROGRESS) {
        KillTimer(hwnd, IDT_AI_STEP);
        g_aiThinking = false;
        return;
    }

    if (g_game->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
        if (!g_aiThinking) {
            g_aiThinking = true;
            SetTimer(hwnd, IDT_AI_STEP, 260, nullptr);
        }
    } else {
        KillTimer(hwnd, IDT_AI_STEP);
        g_aiThinking = false;
    }
}

// ==================== Custom Owner-Draw Button Renderer ====================

void DrawFrameThickness(HDC hdc, RECT rc, HBRUSH brush, int thickness) {
    for (int i = 0; i < thickness; ++i) {
        FrameRect(hdc, &rc, brush);
        InflateRect(&rc, -1, -1);
    }
}

void DrawCustomButton(const DRAWITEMSTRUCT* dis) {
    if (!dis) return;

    int id = static_cast<int>(dis->CtlID);
    RECT rc = dis->rcItem;
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0) return;

    HDC memDC = CreateCompatibleDC(dis->hDC);
    HBITMAP memBmp = CreateCompatibleBitmap(dis->hDC, w, h);
    HGDIOBJ oldBmp = SelectObject(memDC, memBmp);

    RECT localRc = { 0, 0, w, h };

    char textBuf[128] = {};
    GetWindowTextA(dis->hwndItem, textBuf, sizeof(textBuf));
    std::string text(textBuf);

    bool isDisabled = (dis->itemState & ODS_DISABLED) != 0;
    bool isPressed  = (dis->itemState & ODS_SELECTED) != 0;
    bool isHovered  = (GetPropA(dis->hwndItem, "IsHovered") != nullptr);

    COLORREF fillCol   = COL_TEAL_CARD;
    COLORREF textCol   = COL_WHITE;
    COLORREF borderCol = COL_WHITE;
    int borderThick    = 0;

    // 1. Board Grid Cells
    if (id >= ID_CELL_BASE && id < ID_CELL_BASE + MAX_ROWS * MAX_COLS) {
        int idx = id - ID_CELL_BASE;
        int row = idx / MAX_COLS;
        int col = idx % MAX_COLS;

        fillCol = COL_TEAL_BG;
        char ch = text.empty() ? ' ' : text[0];

        bool is4x4Selected = (g_activeGameId == GameId::FOUR_BY_FOUR && row == g_selRow && col == g_selCol);
        if (is4x4Selected) {
            fillCol = COL_DARK_TEAL;
            textCol = COL_WHITE;
        } else {
            if (!isDisabled && !g_aiThinking && isHovered && (ch == ' ' || ch == '+')) {
                fillCol = isPressed ? COL_TEAL_CARD : COL_TEAL_HOVER;
            }

            // Player 1 -> Deep Dark Teal (#184A46), Player 2 -> Pure White (#FFFFFF)
            if (g_activeGameId == GameId::WORD) {
                textCol = (g_cellOwner[row][col] == 1) ? COL_DARK_TEAL : COL_WHITE;
            } else if (ch == 'X' || ch == 'S' || (ch >= '1' && ch <= '9' && ((ch - '0') % 2 == 1))) {
                textCol = COL_DARK_TEAL;
            } else if (ch == '?' || ch == '+') {
                textCol = COL_MINT_TEXT;
            } else {
                textCol = COL_WHITE;
            }
        }

        if (g_activeGameId == GameId::PYRAMID || g_activeGameId == GameId::DIAMOND) {
            borderCol = COL_WHITE;
            borderThick = 3;
        }
    }
    // 2. Main Menu Game Buttons
    else if (id > ID_MENU_GAME_BASE && id <= ID_MENU_GAME_BASE + NUM_GAMES) {
        fillCol = (isPressed || isHovered) ? COL_DARK_TEAL : COL_TEAL_CARD;
        textCol = COL_WHITE;
        borderCol = COL_WHITE;
        borderThick = 2;
    }
    // 3. Header Navigation & P1 / P2 Selector Buttons
    else if (id == ID_BTN_BACK_MENU || id == ID_BTN_RESTART ||
             (id >= ID_P1_HUMAN && id <= ID_P1_RAND) ||
             (id >= ID_P2_HUMAN && id <= ID_P2_RAND)) {
        bool isActiveChoice =
            (id == ID_P1_HUMAN && g_p1Choice == PlayerChoice::HUMAN) ||
            (id == ID_P1_AI    && g_p1Choice == PlayerChoice::SMART_AI) ||
            (id == ID_P1_RAND  && g_p1Choice == PlayerChoice::RANDOM_BOT) ||
            (id == ID_P2_HUMAN && g_p2Choice == PlayerChoice::HUMAN) ||
            (id == ID_P2_AI    && g_p2Choice == PlayerChoice::SMART_AI) ||
            (id == ID_P2_RAND  && g_p2Choice == PlayerChoice::RANDOM_BOT);

        if (isDisabled) {
            fillCol = COL_MUTED_FILL;
            textCol = COL_MUTED_TEXT;
            borderCol = COL_MUTED_TEXT;
            borderThick = 1;
        } else if (isActiveChoice) {
            fillCol = COL_DARK_TEAL;
            textCol = COL_WHITE;
            borderCol = COL_WHITE;
            borderThick = 2;
        } else {
            fillCol = (isHovered || isPressed) ? COL_DARK_TEAL : COL_TEAL_CARD;
            textCol = COL_WHITE;
            borderCol = COL_WHITE;
            borderThick = 1;
        }
    }
    // 4. Numerical (1..9) & Word (A..Z) Selector Buttons
    else if ((id >= ID_NUM_BTN_BASE + 1 && id <= ID_NUM_BTN_BASE + 9) ||
             (id >= ID_CHAR_BTN_BASE && id < ID_CHAR_BTN_BASE + 26)) {
        bool isSelectedChip = false;
        if (id >= ID_NUM_BTN_BASE + 1 && id <= ID_NUM_BTN_BASE + 9) {
            isSelectedChip = !isDisabled && ((id - ID_NUM_BTN_BASE) == g_selectedNum);
        } else {
            isSelectedChip = !isDisabled && (static_cast<char>('A' + (id - ID_CHAR_BTN_BASE)) == g_selectedLetter);
        }

        if (isDisabled) {
            fillCol = COL_MUTED_FILL;
            textCol = COL_MUTED_TEXT;
            borderCol = COL_MUTED_TEXT;
            borderThick = 1;
        } else if (isSelectedChip) {
            fillCol = COL_DARK_TEAL;
            textCol = COL_WHITE;
            borderCol = COL_WHITE;
            borderThick = 2;
        } else {
            fillCol = (isHovered || isPressed) ? COL_TEAL_HOVER : COL_TEAL_CARD;
            textCol = COL_WHITE;
            borderCol = COL_WHITE;
            borderThick = 1;
        }
    }

    HBRUSH hFill = CreateSolidBrush(fillCol);
    FillRect(memDC, &localRc, hFill);
    DeleteObject(hFill);

    if (borderThick > 0) {
        HBRUSH hBorder = CreateSolidBrush(borderCol);
        DrawFrameThickness(memDC, localRc, hBorder, borderThick);
        DeleteObject(hBorder);
    }

    if (!text.empty() && text != " ") {
        HFONT hFont = reinterpret_cast<HFONT>(SendMessageA(dis->hwndItem, WM_GETFONT, 0, 0));
        HGDIOBJ oldFont = hFont ? SelectObject(memDC, hFont) : nullptr;

        SetBkMode(memDC, TRANSPARENT);
        SetTextColor(memDC, textCol);
        DrawTextA(memDC, text.c_str(), -1, &localRc, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

        if (oldFont) SelectObject(memDC, oldFont);
    }

    BitBlt(dis->hDC, rc.left, rc.top, w, h, memDC, 0, 0, SRCCOPY);
    SelectObject(memDC, oldBmp);
    DeleteObject(memBmp);
    DeleteDC(memDC);
}

// ==================== Move Handling ====================

void HandleCellClick(HWND hwnd, int row, int col) {
    if (!g_game || g_game->get_status() != bgf::GameStatus::IN_PROGRESS) return;
    if (g_aiThinking || g_game->get_current_player().get_type() != bgf::PlayerType::HUMAN) return;

    char sym = g_game->get_current_player().get_symbol();
    int playerNum = (sym == 'X' || sym == 'S' || sym == '1') ? 1 : 2;
    bool moved = false;

    if (g_activeGameId == GameId::FOUR_BY_FOUR) {
        char cell = g_game->get_board().get_cell(row, col);
        if (cell == sym) {
            if (g_selRow == row && g_selCol == col) {
                g_selRow = -1;
                g_selCol = -1;
            } else {
                g_selRow = row;
                g_selCol = col;
            }
            UpdateScreen(hwnd);
            return;
        }
        if (g_selRow == -1) return;

        moved = g_game->submit_move(bgf::Move<char>(row, col, sym, g_selRow, g_selCol));
        if (moved) {
            g_selRow = -1;
            g_selCol = -1;
        }
    } else if (g_activeGameId == GameId::NUMERICAL) {
        if (g_selectedNum < 1 || g_selectedNum > 9) return;
        moved = g_game->submit_move(bgf::Move<char>(row, col, static_cast<char>('0' + g_selectedNum)));
    } else if (g_activeGameId == GameId::WORD) {
        moved = g_game->submit_move(bgf::Move<char>(row, col, g_selectedLetter));
        if (moved) g_cellOwner[row][col] = playerNum;
    } else if (g_activeGameId == GameId::FOUR_IN_ROW) {
        moved = g_game->submit_move(bgf::Move<char>(0, col, sym));
    } else {
        moved = g_game->submit_move(bgf::Move<char>(row, col, sym));
    }

    if (moved) {
        UpdateScreen(hwnd);
    }
}

// ==================== Window Procedure ====================

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_CREATE) {
        g_brushTealBg = CreateSolidBrush(COL_TEAL_BG);
        g_brushWhite  = CreateSolidBrush(COL_WHITE);

        // Fonts
        g_fontTitle = CreateFontA(28, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        g_fontSub = CreateFontA(18, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        g_fontBtn = CreateFontA(15, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        g_fontSmall = CreateFontA(14, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");

        // --- 1. Create Main Menu Controls ---
        g_menuTitle = CreateWindowA("STATIC", "Board Games Collection",
            WS_VISIBLE | WS_CHILD | SS_CENTER,
            20, 22, 504, 36, hwnd, nullptr, nullptr, nullptr);
        SendMessageA(g_menuTitle, WM_SETFONT, (WPARAM)g_fontTitle, TRUE);

        g_menuSubtitle = CreateWindowA("STATIC", "Choose a game from the menu below to start playing:",
            WS_VISIBLE | WS_CHILD | SS_CENTER,
            20, 62, 504, 24, hwnd, nullptr, nullptr, nullptr);
        SendMessageA(g_menuSubtitle, WM_SETFONT, (WPARAM)g_fontSmall, TRUE);

        for (int i = 0; i < NUM_GAMES; ++i) {
            int col = i % 2;
            int row = i / 2;
            int x = 28 + col * 248;
            int y = 102 + row * 78;
            int btnId = ID_MENU_GAME_BASE + static_cast<int>(kGames[i].id);

            g_menuGameBtns[i] = CreateWindowA("BUTTON", kGames[i].menuLabel,
                WS_VISIBLE | WS_CHILD | BS_OWNERDRAW,
                x, y, 238, 66, hwnd, (HMENU)(INT_PTR)btnId, nullptr, nullptr);
            SendMessageA(g_menuGameBtns[i], WM_SETFONT, (WPARAM)g_fontBtn, TRUE);
            AttachHoverEffect(g_menuGameBtns[i]);
        }

        g_menuFooter = CreateWindowA("STATIC", "------------------------------------------------------------------------",
            WS_VISIBLE | WS_CHILD | SS_CENTER,
            20, 590, 504, 26, hwnd, nullptr, nullptr, nullptr);
        SendMessageA(g_menuFooter, WM_SETFONT, (WPARAM)g_fontSmall, TRUE);

        // --- 2. Create Game Screen Controls (initially hidden) ---
        g_btnBack = CreateWindowA("BUTTON", "Menu",
            WS_CHILD | BS_OWNERDRAW,
            16, 10, 86, 32, hwnd, (HMENU)(INT_PTR)ID_BTN_BACK_MENU, nullptr, nullptr);
        SendMessageA(g_btnBack, WM_SETFONT, (WPARAM)g_fontBtn, TRUE);
        AttachHoverEffect(g_btnBack);

        g_gameTitle = CreateWindowA("STATIC", "",
            WS_CHILD | SS_CENTER | SS_CENTERIMAGE,
            108, 10, 322, 32, hwnd, nullptr, nullptr, nullptr);
        SendMessageA(g_gameTitle, WM_SETFONT, (WPARAM)g_fontSub, TRUE);

        g_btnRestart = CreateWindowA("BUTTON", "Restart",
            WS_CHILD | BS_OWNERDRAW,
            436, 10, 92, 32, hwnd, (HMENU)(INT_PTR)ID_BTN_RESTART, nullptr, nullptr);
        SendMessageA(g_btnRestart, WM_SETFONT, (WPARAM)g_fontBtn, TRUE);
        AttachHoverEffect(g_btnRestart);

        // Player 1 Selector Row
        g_p1Label = CreateWindowA("STATIC", "Player 1 (X):",
            WS_CHILD | SS_LEFT | SS_CENTERIMAGE,
            16, 50, 114, 30, hwnd, nullptr, nullptr, nullptr);
        SendMessageA(g_p1Label, WM_SETFONT, (WPARAM)g_fontSmall, TRUE);

        g_btnP1Human = CreateWindowA("BUTTON", "Human",
            WS_CHILD | BS_OWNERDRAW,
            134, 50, 126, 30, hwnd, (HMENU)(INT_PTR)ID_P1_HUMAN, nullptr, nullptr);
        SendMessageA(g_btnP1Human, WM_SETFONT, (WPARAM)g_fontBtn, TRUE);
        AttachHoverEffect(g_btnP1Human);

        g_btnP1AI = CreateWindowA("BUTTON", "Smart AI",
            WS_CHILD | BS_OWNERDRAW,
            266, 50, 128, 30, hwnd, (HMENU)(INT_PTR)ID_P1_AI, nullptr, nullptr);
        SendMessageA(g_btnP1AI, WM_SETFONT, (WPARAM)g_fontBtn, TRUE);
        AttachHoverEffect(g_btnP1AI);

        g_btnP1Rand = CreateWindowA("BUTTON", "Random",
            WS_CHILD | BS_OWNERDRAW,
            400, 50, 128, 30, hwnd, (HMENU)(INT_PTR)ID_P1_RAND, nullptr, nullptr);
        SendMessageA(g_btnP1Rand, WM_SETFONT, (WPARAM)g_fontBtn, TRUE);
        AttachHoverEffect(g_btnP1Rand);

        // Player 2 Selector Row
        g_p2Label = CreateWindowA("STATIC", "Player 2 (O):",
            WS_CHILD | SS_LEFT | SS_CENTERIMAGE,
            16, 86, 114, 30, hwnd, nullptr, nullptr, nullptr);
        SendMessageA(g_p2Label, WM_SETFONT, (WPARAM)g_fontSmall, TRUE);

        g_btnP2Human = CreateWindowA("BUTTON", "Human",
            WS_CHILD | BS_OWNERDRAW,
            134, 86, 126, 30, hwnd, (HMENU)(INT_PTR)ID_P2_HUMAN, nullptr, nullptr);
        SendMessageA(g_btnP2Human, WM_SETFONT, (WPARAM)g_fontBtn, TRUE);
        AttachHoverEffect(g_btnP2Human);

        g_btnP2AI = CreateWindowA("BUTTON", "Smart AI",
            WS_CHILD | BS_OWNERDRAW,
            266, 86, 128, 30, hwnd, (HMENU)(INT_PTR)ID_P2_AI, nullptr, nullptr);
        SendMessageA(g_btnP2AI, WM_SETFONT, (WPARAM)g_fontBtn, TRUE);
        AttachHoverEffect(g_btnP2AI);

        g_btnP2Rand = CreateWindowA("BUTTON", "Random",
            WS_CHILD | BS_OWNERDRAW,
            400, 86, 128, 30, hwnd, (HMENU)(INT_PTR)ID_P2_RAND, nullptr, nullptr);
        SendMessageA(g_btnP2Rand, WM_SETFONT, (WPARAM)g_fontBtn, TRUE);
        AttachHoverEffect(g_btnP2Rand);

        // Hint & Live Status
        g_gameHint = CreateWindowA("STATIC", "",
            WS_CHILD | SS_CENTER,
            16, 122, 512, 20, hwnd, nullptr, nullptr, nullptr);
        SendMessageA(g_gameHint, WM_SETFONT, (WPARAM)g_fontSmall, TRUE);

        g_statusText = CreateWindowA("STATIC", "",
            WS_CHILD | SS_CENTER,
            16, 144, 512, 26, hwnd, nullptr, nullptr, nullptr);
        SendMessageA(g_statusText, WM_SETFONT, (WPARAM)g_fontSub, TRUE);

        // Numerical Tic-Tac-Toe digit buttons (1..9)
        for (int n = 1; n <= 9; ++n) {
            int x = 22 + (n - 1) * 56;
            std::string lbl = std::to_string(n);
            g_numBtns[n] = CreateWindowA("BUTTON", lbl.c_str(),
                WS_CHILD | BS_OWNERDRAW,
                x, 176, 50, 38, hwnd, (HMENU)(INT_PTR)(ID_NUM_BTN_BASE + n), nullptr, nullptr);
            SendMessageA(g_numBtns[n], WM_SETFONT, (WPARAM)g_fontBtn, TRUE);
            AttachHoverEffect(g_numBtns[n]);
        }

        // Word Tic-Tac-Toe letter buttons (A..Z)
        for (int i = 0; i < 26; ++i) {
            int row = i / 13;
            int col = i % 13;
            int x = 18 + col * 39;
            int y = 174 + row * 32;
            std::string lbl(1, static_cast<char>('A' + i));
            g_charBtns[i] = CreateWindowA("BUTTON", lbl.c_str(),
                WS_CHILD | BS_OWNERDRAW,
                x, y, 36, 28, hwnd, (HMENU)(INT_PTR)(ID_CHAR_BTN_BASE + i), nullptr, nullptr);
            SendMessageA(g_charBtns[i], WM_SETFONT, (WPARAM)g_fontSmall, TRUE);
            AttachHoverEffect(g_charBtns[i]);
        }

        // Board grid buttons (up to 6x7)
        for (int r = 0; r < MAX_ROWS; ++r) {
            for (int c = 0; c < MAX_COLS; ++c) {
                int id = ID_CELL_BASE + r * MAX_COLS + c;
                g_cells[r][c] = CreateWindowA("BUTTON", " ",
                    WS_CHILD | BS_OWNERDRAW,
                    0, 0, 50, 50, hwnd, (HMENU)(INT_PTR)id, nullptr, nullptr);
                AttachHoverEffect(g_cells[r][c]);
            }
        }

        ShowMainMenu(hwnd);
        return 0;
    }

    if (msg == WM_TIMER && wParam == IDT_AI_STEP) {
        KillTimer(hwnd, IDT_AI_STEP);
        g_aiThinking = false;

        if (g_game && g_game->get_status() == bgf::GameStatus::IN_PROGRESS &&
            g_game->get_current_player().get_type() != bgf::PlayerType::HUMAN) {

            char sym = g_game->get_current_player().get_symbol();
            int actingPlayerNum = (sym == 'X' || sym == 'S' || sym == '1') ? 1 : 2;
            auto beforeMat = g_game->get_board().get_board_matrix();

            g_game->step_ai();

            // Track cell owner for Word Tic-Tac-Toe two-tone coloring
            if (g_activeGameId == GameId::WORD) {
                const auto& afterMat = g_game->get_board().get_board_matrix();
                for (size_t r = 0; r < afterMat.size() && r < MAX_ROWS; ++r) {
                    for (size_t c = 0; c < afterMat[r].size() && c < MAX_COLS; ++c) {
                        if (beforeMat[r][c] != afterMat[r][c] && afterMat[r][c] != ' ') {
                            g_cellOwner[r][c] = actingPlayerNum;
                        }
                    }
                }
            }

            UpdateScreen(hwnd);
        }
        return 0;
    }

    if (msg == WM_ERASEBKGND) {
        HDC hdc = reinterpret_cast<HDC>(wParam);
        RECT rc;
        GetClientRect(hwnd, &rc);
        FillRect(hdc, &rc, g_brushTealBg);
        return 1;
    }

    if (msg == WM_PAINT) {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);

        if (g_activeGameId != GameId::NONE &&
            g_activeGameId != GameId::PYRAMID &&
            g_activeGameId != GameId::DIAMOND &&
            g_boardRows > 0 && g_boardCols > 0) {
            int lineThickness = (g_cellGap >= 8) ? 6 : 4;
            int totalW = g_boardCols * g_cellSize + (g_boardCols - 1) * g_cellGap;
            int totalH = g_boardRows * g_cellSize + (g_boardRows - 1) * g_cellGap;

            for (int c = 1; c < g_boardCols; ++c) {
                int gapLeft = g_boardStartX + c * g_cellSize + (c - 1) * g_cellGap;
                int lineX = gapLeft + (g_cellGap - lineThickness) / 2;
                RECT rLine = { lineX, g_boardStartY, lineX + lineThickness, g_boardStartY + totalH };
                FillRect(hdc, &rLine, g_brushWhite);
            }

            for (int r = 1; r < g_boardRows; ++r) {
                int gapTop = g_boardStartY + r * g_cellSize + (r - 1) * g_cellGap;
                int lineY = gapTop + (g_cellGap - lineThickness) / 2;
                RECT rLine = { g_boardStartX, lineY, g_boardStartX + totalW, lineY + lineThickness };
                FillRect(hdc, &rLine, g_brushWhite);
            }
        }

        EndPaint(hwnd, &ps);
        return 0;
    }

    if (msg == WM_CTLCOLORSTATIC) {
        HDC hdc = reinterpret_cast<HDC>(wParam);
        HWND ctrl = reinterpret_cast<HWND>(lParam);
        SetBkMode(hdc, TRANSPARENT);
        if (ctrl == g_p1Label) {
            SetTextColor(hdc, COL_DARK_TEAL);
        } else if (ctrl == g_menuSubtitle || ctrl == g_menuFooter || ctrl == g_gameHint) {
            SetTextColor(hdc, COL_MINT_TEXT);
        } else {
            SetTextColor(hdc, COL_WHITE);
        }
        return reinterpret_cast<LRESULT>(g_brushTealBg);
    }

    if (msg == WM_DRAWITEM) {
        DrawCustomButton(reinterpret_cast<const DRAWITEMSTRUCT*>(lParam));
        return TRUE;
    }

    if (msg == WM_CHAR) {
        bool humanActiveTurn = (g_game && g_game->get_status() == bgf::GameStatus::IN_PROGRESS &&
                                !g_aiThinking && g_game->get_current_player().get_type() == bgf::PlayerType::HUMAN);
        if (humanActiveTurn && g_activeGameId == GameId::WORD && std::isalpha(static_cast<unsigned char>(wParam))) {
            g_selectedLetter = static_cast<char>(std::toupper(static_cast<unsigned char>(wParam)));
            UpdateScreen(hwnd);
            return 0;
        }
        if (humanActiveTurn && g_activeGameId == GameId::NUMERICAL && wParam >= '1' && wParam <= '9') {
            int num = static_cast<int>(wParam - '0');
            if (IsWindowEnabled(g_numBtns[num])) {
                g_selectedNum = num;
                UpdateScreen(hwnd);
            }
            return 0;
        }
    }

    if (msg == WM_COMMAND) {
        int id = LOWORD(wParam);

        if (id > ID_MENU_GAME_BASE && id <= ID_MENU_GAME_BASE + NUM_GAMES) {
            SelectGame(hwnd, static_cast<GameId>(id - ID_MENU_GAME_BASE));
            return 0;
        }

        if (id == ID_BTN_BACK_MENU) {
            ShowMainMenu(hwnd);
            return 0;
        }
        if (id == ID_BTN_RESTART) {
            StartCurrentGame(hwnd);
            return 0;
        }

        // Player 1 Type Selection
        if (id == ID_P1_HUMAN || id == ID_P1_AI || id == ID_P1_RAND) {
            g_p1Choice = (id == ID_P1_HUMAN) ? PlayerChoice::HUMAN
                       : (id == ID_P1_AI)    ? PlayerChoice::SMART_AI
                                             : PlayerChoice::RANDOM_BOT;
            StartCurrentGame(hwnd);
            return 0;
        }

        // Player 2 Type Selection
        if (id == ID_P2_HUMAN || id == ID_P2_AI || id == ID_P2_RAND) {
            g_p2Choice = (id == ID_P2_HUMAN) ? PlayerChoice::HUMAN
                       : (id == ID_P2_AI)    ? PlayerChoice::SMART_AI
                                             : PlayerChoice::RANDOM_BOT;
            StartCurrentGame(hwnd);
            return 0;
        }

        if (id >= ID_NUM_BTN_BASE + 1 && id <= ID_NUM_BTN_BASE + 9) {
            g_selectedNum = id - ID_NUM_BTN_BASE;
            UpdateScreen(hwnd);
            return 0;
        }

        if (id >= ID_CHAR_BTN_BASE && id < ID_CHAR_BTN_BASE + 26) {
            g_selectedLetter = static_cast<char>('A' + (id - ID_CHAR_BTN_BASE));
            UpdateScreen(hwnd);
            return 0;
        }

        if (id >= ID_CELL_BASE && id < ID_CELL_BASE + MAX_ROWS * MAX_COLS) {
            int idx = id - ID_CELL_BASE;
            int row = idx / MAX_COLS;
            int col = idx % MAX_COLS;
            HandleCellClick(hwnd, row, col);
            SetFocus(hwnd);
            return 0;
        }
        SetFocus(hwnd);
        return 0;
    }

    if (msg == WM_DESTROY) {
        KillTimer(hwnd, IDT_AI_STEP);
        if (g_fontTitle)   DeleteObject(g_fontTitle);
        if (g_fontSub)     DeleteObject(g_fontSub);
        if (g_fontBtn)     DeleteObject(g_fontBtn);
        if (g_fontSmall)   DeleteObject(g_fontSmall);
        if (g_fontCell)    DeleteObject(g_fontCell);
        if (g_brushTealBg) DeleteObject(g_brushTealBg);
        if (g_brushWhite)  DeleteObject(g_brushWhite);
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int) {
    WNDCLASSA wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "FCAIBoardGamesWindow";
    wc.hbrBackground = nullptr;
    wc.hCursor = LoadCursorA(nullptr, MAKEINTRESOURCEA(32512));
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA(
        "FCAIBoardGamesWindow",
        "Board Games Collection - Main Menu",
        (WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX) | WS_CLIPCHILDREN,
        CW_USEDEFAULT, CW_USEDEFAULT, 560, 715,
        nullptr, nullptr, hInstance, nullptr
    );

    ShowWindow(hwnd, SW_SHOWNORMAL);
    UpdateWindow(hwnd);
    SetForegroundWindow(hwnd);

    MSG msg;
    while (GetMessageA(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}
