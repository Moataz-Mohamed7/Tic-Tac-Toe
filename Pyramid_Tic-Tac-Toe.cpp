#include "Pyramid_Tic-Tac-Toe.h"
#include <algorithm>
#include <iostream>
#include <limits>

BoardPyramid::BoardPyramid():bgf::Board<char>(3,5, BLANK) {
    for (int i = 0 ; i < 3 ; i++ ){
        for (int j = 0 ; j < 5 ; j++ ){
            if ( (i == 0 && j == 0) || (i == 0 && j == 1) || (i == 0 && j == 3) || (i == 0 && j == 4)) board[i][j] = invalid;
            else if ((i == 1 && j == 0) || (i == 1 && j == 4)) board[i][j] = invalid;
        } // to fill all unusable cells by #
    }
}

bool BoardPyramid::update_board(const bgf::Move<char>& move) {
    int x = move.get_x(); // destination row
    int y = move.get_y(); // destination column
    char sym = move.get_symbol(); // player symbol (X or O)

    if (!in_bounds(x, y) || board[x][y] == invalid || board[x][y] != BLANK) {
        return false;
    } // checks all invalid conditions whether is not blank or invalid

    board[x][y] = sym;  // update the place by the new one
    ++n_moves;  //increment total move counter
    return true;
}

bool BoardPyramid::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK || board[x][y] == invalid) {
        return false;
    } // checks all invalid conditions whether blank or invalid

    board[x][y] = BLANK;  // clear the destination cell
    --n_moves; // decrement total move counter
    return true;
}

bool BoardPyramid::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    if ((board[0][2] == s && board[1][1] == s && board[2][0] == s) ||
        (board[0][2] == s && board[1][3] == s && board[2][4] == s)) {
        return true;
    } // check diagonals

    return (board[0][2] == s && board[1][2] == s && board[2][2] == s) ||
           (board[1][1] == s && board[1][2] == s && board[1][3] == s) ||
           (board[2][0] == s && board[2][1] == s && board[2][2] == s) ||
           (board[2][1] == s && board[2][2] == s && board[2][3] == s) ||
           (board[2][2] == s && board[2][3] == s && board[2][4] == s);
} // check horizontal 3 in a row and vertical 3 in a row

bool BoardPyramid::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player); // all cells have symbols 
}

std::unique_ptr<bgf::Board<char>> BoardPyramid::clone() const {
    return std::make_unique<BoardPyramid>(*this);
} //create a unique pointer points to the board that AI will use later

std::vector<bgf::Move<char>> BoardPyramid::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK && board[i][j] != invalid ) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
} // scan the 3x5 grid and add all empty playable cells to the valid moves vector

BoardPyramidConsoleUI::BoardPyramidConsoleUI()
    : bgf::ConsoleUI<char>(3) {   // cell size equal 3 char to put the X or O in the middle
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> BoardPyramidConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<BoardPyramidMinimaxPlayer>(name, symbol, 9);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> BoardPyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x (0 to 2) and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || (x == 0 && y != 2) || (x == 1 && (y < 1 || y > 3)) || (x == 2 && (y < 0 || y > 4))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers, the first between 0 and 2, and the second between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

// Constructor: Initializes the AI player with full-tree search depth (9) by default
BoardPyramidMinimaxPlayer::BoardPyramidMinimaxPlayer(const std::string& name, char symbol, int depth)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI), max_depth(depth) {
}

// Heuristic evaluation fallback if a lower depth is configured: prioritizes key strategic intersections
int BoardPyramidMinimaxPlayer::evaluate_board(const bgf::Board<char>& board, char ai_sym, char opp_sym) const {
    auto grid = board.get_display_matrix();
    int score = 0;

    // (1,2) is the core hub (part of 4 winning lines); (0,2) and (2,2) are part of 3 winning lines each
    const int key_cells[3][3] = {{1, 2, 20}, {0, 2, 15}, {2, 2, 15}};
    for (const auto& cell : key_cells) {
        if (grid[cell[0]][cell[1]] == ai_sym) score += cell[2];
        else if (grid[cell[0]][cell[1]] == opp_sym) score -= cell[2];
    }

    return score;
}

// Recursive Minimax search with Alpha-Beta pruning
int BoardPyramidMinimaxPlayer::minimax(bgf::Board<char>& board, int depth, int alpha, int beta,
                                       bool is_maximizing, char ai_sym, char opp_sym) const {
    bgf::Player<char> ai_dummy("AI", ai_sym, bgf::PlayerType::AI);
    bgf::Player<char> opp_dummy("OPP", opp_sym, bgf::PlayerType::HUMAN);

    // Terminal state checks: prefer faster wins (+depth) and slower losses (-depth)
    if (board.is_win(ai_dummy)) return 1000 + depth;
    if (board.is_win(opp_dummy)) return -1000 - depth;
    if (board.is_draw(ai_dummy) || board.is_draw(opp_dummy)) return 0;

    if (depth == 0) {
        return evaluate_board(board, ai_sym, opp_sym);
    }

    if (is_maximizing) {
        int max_eval = std::numeric_limits<int>::min();
        auto moves = board.get_valid_moves(ai_sym);

        for (const auto& move : moves) {
            board.update_board(move);
            int eval = minimax(board, depth - 1, alpha, beta, false, ai_sym, opp_sym);
            board.undo_move(move);

            max_eval = std::max(max_eval, eval);
            alpha = std::max(alpha, eval);
            if (beta <= alpha) break; // Beta cut-off
        }
        return max_eval;
    } else {
        int min_eval = std::numeric_limits<int>::max();
        auto moves = board.get_valid_moves(opp_sym);

        for (const auto& move : moves) {
            board.update_board(move);
            int eval = minimax(board, depth - 1, alpha, beta, true, ai_sym, opp_sym);
            board.undo_move(move);

            min_eval = std::min(min_eval, eval);
            beta = std::min(beta, eval);
            if (beta <= alpha) break; // Alpha cut-off
        }
        return min_eval;
    }
}

// Clones the board and selects the optimal move via Minimax
std::optional<bgf::Move<char>> BoardPyramidMinimaxPlayer::choose_move() {
    if (!boardPtr) return std::nullopt;

    char ai_sym = get_symbol();
    char opp_sym = (ai_sym == 'X') ? 'O' : 'X';

    std::unique_ptr<bgf::Board<char>> sim_board = boardPtr->clone();
    auto valid_moves = sim_board->get_valid_moves(ai_sym);

    if (valid_moves.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    bgf::Move<char> best_move = valid_moves[0];

    int alpha = std::numeric_limits<int>::min();
    int beta = std::numeric_limits<int>::max();

    for (const auto& move : valid_moves) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, max_depth - 1, alpha, beta, false, ai_sym, opp_sym);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
        alpha = std::max(alpha, best_score);
    }

    return best_move;
}