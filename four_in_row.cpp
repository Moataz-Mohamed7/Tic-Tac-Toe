#include "four_in_row.h"
#include <algorithm>
#include <limits>

four_in_row_Board::four_in_row_Board() : bgf::Board<char>(6, 7, BLANK) {}

bool four_in_row_Board::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    char sym = move.get_symbol();
    if ((sym != 'X' && sym != 'O') || col < 0 || col >= columns) return false;

    int row = positions[col];
    if (!in_bounds(row, col) || board[row][col] != BLANK) return false;
    
    board[row][col] = sym;
    --positions[col]; // update the avaliable row for this column.
    ++n_moves;
    return true;
}

// looks for any 4 matching symbol in a row, column, or diagonal
bool four_in_row_Board::has_four_in_row(char sym) const {
    // Horizontal
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c <= columns - 4; ++c)
            if (board[r][c] == sym && board[r][c + 1] == sym &&
                board[r][c + 2] == sym && board[r][c + 3] == sym)
                return true;

    // Vertical
    for (int r = 0; r <= rows - 4; ++r)
        for (int c = 0; c < columns; ++c)
            if (board[r][c] == sym && board[r + 1][c] == sym &&
                board[r + 2][c] == sym && board[r + 3][c] == sym)
                return true;

    // Diagonal down-right (\) and up-right (/)
    for (int r = 0; r <= rows - 4; ++r) {
        for (int c = 0; c <= columns - 4; ++c) {
            if (board[r][c] == sym && board[r + 1][c + 1] == sym &&
                board[r + 2][c + 2] == sym && board[r + 3][c + 3] == sym)
                return true;
            if (board[r + 3][c] == sym && board[r + 2][c + 1] == sym &&
                board[r + 1][c + 2] == sym && board[r][c + 3] == sym)
                return true;
        }
    }

    return false;
}

bool four_in_row_Board::is_win(const bgf::Player<char>& player) const {
    return has_four_in_row(player.get_symbol());
}

bool four_in_row_Board::is_draw(const bgf::Player<char>& player) const {
    (void)player; // this line is a trick just because i didn't use the player parameter i have to tell the compiler that i did this on purpose. 
    return is_full() && !has_four_in_row('X') && !has_four_in_row('O');
}

bool four_in_row_Board::undo_move(const bgf::Move<char>& move) {
    int col = move.get_y();
    if (col < 0 || col >= columns) return false;
    
    int row = positions[col] + 1;
    if (!in_bounds(row, col) || board[row][col] == BLANK) return false;
    
    board[row][col] = BLANK;
    positions[col] = row;
    if (n_moves > 0) --n_moves;
    return true;
}

std::unique_ptr<bgf::Board<char>> four_in_row_Board::clone() const {
    return std::make_unique<four_in_row_Board>(*this);
}

std::vector<bgf::Move<char>> four_in_row_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (symbol != 'X' && symbol != 'O') return moves;

    int order[7] = {3, 2, 4, 1, 5, 0, 6}; // Prefer center columns first
    for (int col : order) {
        int row = positions [col];
        if (in_bounds(row, col) && board[row][col] == BLANK) {
            moves.emplace_back(row, col, symbol);
        }
    }
    return moves;
}

// Scores non-final boards: center control + 2-in-a-row / 3-in-a-row lines
int four_in_row_Board::evaluate_board(char ai_sym) const {
    char opp_sym = (ai_sym == 'X') ? 'O' : 'X';
    int score = 0;

    for (int r = 0; r < rows; ++r) {
        if (board[r][3] == ai_sym) score += 3;
        else if (board[r][3] == opp_sym) score -= 3;
    }

    auto score_line = [&](char a, char b, char c, char d) {
        int ai = (a == ai_sym) + (b == ai_sym) + (c == ai_sym) + (d == ai_sym);
        int opp = (a == opp_sym) + (b == opp_sym) + (c == opp_sym) + (d == opp_sym);
        if (ai > 0 && opp > 0) return; // Blocked line: neither player can complete 4 here
        if (ai == 3) score += 20;
        else if (ai == 2) score += 5;
        if (opp == 3) score -= 25;
        else if (opp == 2) score -= 5;
    };

    for (int r = 0; r < rows; ++r)
        for (int c = 0; c <= columns - 4; ++c)
            score_line(board[r][c], board[r][c + 1], board[r][c + 2], board[r][c + 3]);

    for (int r = 0; r <= rows - 4; ++r)
        for (int c = 0; c < columns; ++c)
            score_line(board[r][c], board[r + 1][c], board[r + 2][c], board[r + 3][c]);

    for (int r = 0; r <= rows - 4; ++r) {
        for (int c = 0; c <= columns - 4; ++c) {
            score_line(board[r][c], board[r + 1][c + 1], board[r + 2][c + 2], board[r + 3][c + 3]);
            score_line(board[r + 3][c], board[r + 2][c + 1], board[r + 1][c + 2], board[r][c + 3]);
        }
    }

    return score;
}
// Simulates moves up to MAX_DEPTH; AI maximizes score, opponent minimizes score
int four_in_row_MinimaxPlayer::minimax(
    four_in_row_Board& sim, int depth, int alpha, int beta, bool ai_turn) const
{
    constexpr int INF = std::numeric_limits<int>::max();
    constexpr int NEG_INF = std::numeric_limits<int>::min();

    char opp = (symbol == 'X') ? 'O' : 'X';

    if (sim.has_four_in_row(symbol)) return 10000 + depth; // Prefer faster wins
    if (sim.has_four_in_row(opp)) return -10000 - depth; // Delay losses if unavoidable
    if (sim.is_full()) return 0;
    if (depth == 0) return sim.evaluate_board(symbol);

    if (ai_turn) {
        int best = NEG_INF;
        for (const auto& m : sim.get_valid_moves(symbol)) {
            if (!sim.update_board(m)) continue;
            best = std::max(best, minimax(sim, depth - 1, alpha, beta, false));
            sim.undo_move(m);
            alpha = std::max(alpha, best);
            if (beta <= alpha) break; // Cut off branches that cannot improve the result
        }
        return best;
    } else {
        int best = INF;
        for (const auto& m : sim.get_valid_moves(opp)) {
            if (!sim.update_board(m)) continue;
            best = std::min(best, minimax(sim, depth - 1, alpha, beta, true));
            sim.undo_move(m);
            beta = std::min(beta, best);
            if (beta <= alpha) break; // Cut off branches that cannot improve the result
        }
        return best;
    }
}

std::optional<bgf::Move<char>> four_in_row_MinimaxPlayer::choose_move() {
    const auto* real_board = dynamic_cast<const four_in_row_Board*>(this->get_board_ptr());
    if (!real_board) return std::nullopt;

    auto copy_ptr = real_board->clone();
    auto* sim = dynamic_cast<four_in_row_Board*>(copy_ptr.get());
    if (!sim) return std::nullopt;

    auto moves = sim->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    constexpr int NEG_INF = std::numeric_limits<int>::min();
    constexpr int INF = std::numeric_limits<int>::max();

    bgf::Move<char> best_move = moves[0];
    int best_score = NEG_INF;

    for (const auto& m : moves) {
        if (!sim->update_board(m)) continue;
        int score = minimax(*sim, MAX_DEPTH - 1, NEG_INF, INF, false);
        sim->undo_move(m);

        if (score > best_score) {
            best_score = score;
            best_move = m;
        }
    }

    return best_move;
}

four_in_row_ConsoleUI::four_in_row_ConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> four_in_row_ConsoleUI::setup_players() 
{
    auto create_player = [this](const std::string& label , char symbol) -> std::shared_ptr <bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            case bgf::PlayerType::AI:
                return std::make_shared<four_in_row_MinimaxPlayer>(name, symbol);
            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<four_in_row_Player>(name, symbol, type);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> four_in_row_ConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int col;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter column (0 to 6): ";

    while (!(std::cin >> col) || col < 0 || col > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a column between 0 and 6: ";
    }

    return bgf::Move<char>(0, col, player.get_symbol());
}
