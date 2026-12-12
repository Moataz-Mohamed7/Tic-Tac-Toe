#include "4x4Tic-Tac-Toe.h"
#include <iostream>  
#include <cmath> // to use abs() function 
#include <limits>  
#include <algorithm>  

Board4x4::Board4x4() : bgf::Board<char>(4, 4, BLANK){
    for (int i = 0 ; i < 4 ; i++ ){
        for (int j = 0 ; j < 4 ; j++ ){
            if ( (i == 0 && j == 0) || (i == 0 && j == 2) || (i == 3 && j == 1) || (i == 3 && j == 3)) board[i][j] = 'O';
            else if ((i == 0 && j == 1) || (i == 0 && j == 3) || (i == 3 && j == 0) || (i == 3 && j == 2)) board[i][j] = 'X';
        } // Fill in all the cells except the ones that are already filled in by default
    } 
}

bool Board4x4::update_board(const bgf::Move<char> &move)
{
    if (!move.has_origin()) return false; // sliding games require both an origin and a destination cell from_x -> x
    // if you send a move without origin it will return nullopt
    int x = move.get_x(); // destination row
    int y = move.get_y(); // destination column
    int from_x = move.get_from_x().value(); // source row
    int from_y = move.get_from_y().value(); // source column
    char sym = move.get_symbol();    // player symbol (X or O)

    if (!in_bounds(x, y) || board[x][y] != BLANK 
        || !in_bounds(from_x, from_y) || board[from_x][from_y] != sym || (abs(from_x - x) + abs(from_y - y) != 1)) {
        return false;
    } // checks all invalid conditions 

    board[x][y] = sym; // update the place by the new one
    board[from_x][from_y] = BLANK; // clear the previous cell
    ++n_moves; //increment total move counter
    return true;
}

bool Board4x4::undo_move(const bgf::Move<char> &move)
{ 
    if (!move.has_origin() || n_moves <= 0) return false;
    int x = move.get_x();
    int y = move.get_y();
    int from_x = move.get_from_x().value();
    int from_y = move.get_from_y().value();
    char sym = move.get_symbol();
    // the same thing but we will exchange our distination and source

    if (!in_bounds(x, y) || board[x][y] != sym
        || !in_bounds(from_x, from_y) || board[from_x][from_y] != BLANK || (abs(from_x - x) + abs(from_y - y) != 1)) {
        return false;
    } // checks all invalid conditions

    board[x][y] = BLANK; // clear the destination cell
    board[from_x][from_y] = sym; // Restore the symbol back to its original cell
    --n_moves; // decrement total move counter
    return true;

}

bool Board4x4::is_win(const bgf::Player<char> &player) const
{
    char s = player.get_symbol(); 
    for (int i = 0 ; i < 4 ; i++){
        for (int j = 0 ; j <= 1 ; j++){
                if(board[i][j] == s && board[i][j+1] == s && board[i][j+2] == s){
                    return true;
            } 
        }
     } // check horizontal 3 in a row
    
     for (int i = 0 ; i <= 1 ; i++){
        for (int j = 0 ; j < 4 ; j++){
                if(board[i][j] == s && board[i+1][j] == s && board[i+2][j] == s){
                    return true;
            }
        }
     } // check vertical 3 in a row
    
     for (int i = 0 ; i <= 1 ; i++){
        for (int j = 0 ; j <=1 ; j++){
                if(board[i][j] == s && board[i+1][j+1] == s && board[i+2][j+2] == s){
                    return true;
            }
        }
     } // check top-left to bottom-right diagonals
     
     for (int i = 0 ; i <= 1 ; i++){
        for (int j = 0 ; j <=1 ; j++){
                if(board[i][j+2] == s && board[i+1][j+1] == s && board[i+2][j] == s){
                    return true;
            }
        }
     } // check top-right to bottom-left diagonals
     return false; // no winning alignment found
}

bool Board4x4::is_draw(const bgf::Player<char> &player) const
{   
    char sym = player.get_symbol();
    char opponent = (sym == 'X') ? 'O' : 'X'; // get_valid_moves already contains moves because sym has not changed yet until your opponent's turn
    return (n_moves >=100 || get_valid_moves(opponent).empty()) && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> Board4x4::clone() const 
{
    return std::make_unique<Board4x4>(*this);
} //create a unique pointer points to the board that AI will use later

std::vector<bgf::Move<char>> Board4x4::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    moves.reserve(16);
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (board[i][j] == symbol){
               if (in_bounds(i-1,j) && board[i-1][j] == BLANK ) moves.emplace_back(i-1, j, symbol, i, j);
                if (in_bounds(i+1,j) && board[i+1][j] == BLANK ) moves.emplace_back(i+1,j, symbol, i, j);
                if (in_bounds(i,j-1) && board[i][j-1] == BLANK ) moves.emplace_back(i,j-1, symbol, i, j);
                if (in_bounds(i,j+1) && board[i][j+1] == BLANK ) moves.emplace_back(i,j+1, symbol, i, j); 
            }
        } 
        }
        return moves;
    } // Check all 4 adjacent cells (up, down, left, right) and add if empty

Board4x4ConsoleUI::Board4x4ConsoleUI()
    : bgf::ConsoleUI<char>(3) { // cell size equal 3 char to put the X or O in the middle
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Board4x4ConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> { // helper lambda to avoid duplicating setup logic for Player X and Player O
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<Board4x4MinimaxPlayer>(name, symbol, 5);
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

// reads and validates the source and destination coordinates from a human player via console
std::optional<bgf::Move<char>> Board4x4ConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int to_x, to_y, from_x, from_y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter from_x, from_y, to_x, and to_y (0 to 3): ";
    // ensure all 4 coordinates are within [0, 3]
    while (!(std::cin >> from_x >> from_y >> to_x >> to_y ) || to_x < 0 || to_x > 3 || to_y < 0 || to_y > 3 || from_x < 0 || from_x > 3 || from_y < 0 || from_y > 3) {
        std::cin.clear(); // reset stream error flags
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // flush invalid buffer input
        std::cout << "Invalid input. Please enter four numbers between 0 and 3: ";
    }
    // construct Move with destination first, player symbol, and origin coordinates
    return bgf::Move<char>(to_x, to_y, player.get_symbol(), from_x, from_y);
}

// Constructor: Initializes the AI player with its name, symbol, AI type, and lookahead depth
Board4x4MinimaxPlayer::Board4x4MinimaxPlayer(const std::string& name, char symbol, int depth)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI), max_depth(depth) {
}

// Heuristic evaluation function used when depth reaches 0 without a terminal win/draw
int Board4x4MinimaxPlayer::evaluate_board(const bgf::Board<char>& board, char ai_sym, char opp_sym) const {
    auto grid = board.get_display_matrix();
    int score = 0;

    // 1. Reward control of the 4 central squares (highest mobility and diagonal coverage)
    const int center_coords[4][2] = {{1, 1}, {1, 2}, {2, 1}, {2, 2}};
    for (const auto& pos : center_coords) {
        if (grid[pos[0]][pos[1]] == ai_sym) score += 15;
        else if (grid[pos[0]][pos[1]] == opp_sym) score -= 15;
    }

    // Helper lambda to evaluate any 3-cell line (2-in-a-row with 1 empty space ' ')
    auto score_window = [&](char c1, char c2, char c3) {
        int ai_count = (c1 == ai_sym) + (c2 == ai_sym) + (c3 == ai_sym);
        int opp_count = (c1 == opp_sym) + (c2 == opp_sym) + (c3 == opp_sym);
        int empty_count = (c1 == ' ') + (c2 == ' ') + (c3 == ' ');

        if (ai_count == 2 && empty_count == 1) score += 25;       // Offensive threat
        else if (opp_count == 2 && empty_count == 1) score -= 30; // Defensive priority
    };

    // 2. Evaluate all horizontal and vertical 3-cell windows
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 2; ++j) {
            score_window(grid[i][j], grid[i][j + 1], grid[i][j + 2]);
            score_window(grid[j][i], grid[j + 1][i], grid[j + 2][i]);
        }
    }

    // 3. Evaluate all main and anti-diagonal 3-cell windows
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            score_window(grid[i][j], grid[i + 1][j + 1], grid[i + 2][j + 2]);
            score_window(grid[i][j + 2], grid[i + 1][j + 1], grid[i + 2][j]);
        }
    }

    return score;
}

// Recursive Minimax search with Alpha-Beta pruning
int Board4x4MinimaxPlayer::minimax(bgf::Board<char>& board, int depth, int alpha, int beta,
                                   bool is_maximizing, char ai_sym, char opp_sym) const {
    bgf::Player<char> ai_dummy("AI", ai_sym, bgf::PlayerType::AI);
    bgf::Player<char> opp_dummy("OPP", opp_sym, bgf::PlayerType::HUMAN);

    // Terminal state checks: prefer faster wins (+depth) and slower losses (-depth)
    if (board.is_win(ai_dummy)) return 1000 + depth;
    if (board.is_win(opp_dummy)) return -1000 - depth;
    if (board.is_draw(ai_dummy) || board.is_draw(opp_dummy)) return 0;

    // Depth limit reached: return static heuristic score
    if (depth == 0) {
        return evaluate_board(board, ai_sym, opp_sym);
    }

    if (is_maximizing) {
        int max_eval = std::numeric_limits<int>::min();
        auto moves = board.get_valid_moves(ai_sym);

        for (const auto& move : moves) {
            board.update_board(move); // Apply candidate move
            int eval = minimax(board, depth - 1, alpha, beta, false, ai_sym, opp_sym);
            board.undo_move(move);    // Revert move to restore state

            max_eval = std::max(max_eval, eval);
            alpha = std::max(alpha, eval);
            if (beta <= alpha) break; // Beta cut-off (prune remaining branches)
        }
        return max_eval;
    } else {
        int min_eval = std::numeric_limits<int>::max();
        auto moves = board.get_valid_moves(opp_sym);

        for (const auto& move : moves) {
            board.update_board(move); // Simulate opponent's candidate move
            int eval = minimax(board, depth - 1, alpha, beta, true, ai_sym, opp_sym);
            board.undo_move(move);    // Revert move to restore state

            min_eval = std::min(min_eval, eval);
            beta = std::min(beta, eval);
            if (beta <= alpha) break; // Alpha cut-off (prune remaining branches)
        }
        return min_eval;
    }
}

// Entry point called by GameEngine: clones the board and returns the optimal AI move
std::optional<bgf::Move<char>> Board4x4MinimaxPlayer::choose_move() {
    if (!boardPtr) return std::nullopt; // Safety guard against unbound board pointer

    char ai_sym = get_symbol();
    char opp_sym = (ai_sym == 'X') ? 'O' : 'X';

    // Clone the board so AI simulations never alter the live game state
    std::unique_ptr<bgf::Board<char>> sim_board = boardPtr->clone();
    auto valid_moves = sim_board->get_valid_moves(ai_sym);

    if (valid_moves.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    bgf::Move<char> best_move = valid_moves[0];

    int alpha = std::numeric_limits<int>::min();
    int beta = std::numeric_limits<int>::max();

    // Evaluate each root move and pick the one with the highest Minimax score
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