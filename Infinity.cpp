#include "Infinity.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <queue>



infinityBoard::infinityBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool infinityBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || (sym != 'X' && sym != 'O')) {
        return false;
    }

    board[x][y] = sym;
    add_to_queue(move);
    if (lastmoves.size() > 6){
        remove_from_board(get_front());
        pop_from_queue();
    }
    ++n_moves;

    return true;
}

bool infinityBoard::is_win(const bgf::Player<char>& player) const
{
    return checkwin(player.get_symbol());
}

bool infinityBoard::checkwin(char sym) const
{   
    auto has_three_in_row = [](char a, char b, char c, char sym){
        return (a == sym && b == sym && c == sym);
    };
    const int rows = 3; const int col = 3;
    // Check the row.
    for (int i = 0; i < rows; ++i) {
        if (has_three_in_row(board[i][0], board[i][1], board[i][2], sym)) {
            return true;
        }
    }
   
    // Check the column.
    for (int i = 0; i < col; ++i){
        if ( has_three_in_row(board[0][i], board[1][i], board[2][i], sym)) {
            return true;
        }
    }
   
    // check the diagonals.
    if ( has_three_in_row (board[0][0], board[1][1], board[2][2], sym)) {
        return true;
    }
    
    if ( has_three_in_row (board[0][2], board[1][1], board[2][0], sym)) {
        return true;
    }

    return false;
}

bool infinityBoard::is_draw(const bgf::Player<char>& player) const
{
    // this line is to let the compiler know i didn't use the player on purpose so i don't get a warning.
    (void)player;
    return false;
}

bool infinityBoard::remove_from_board(const bgf::Move<char>& move)
{
    board[move.get_x()][move.get_y()] = BLANK;
    return true;
}

bool infinityBoard::pop_from_queue()
{
    if(lastmoves.empty()){return false; }

    lastmoves.pop();
    return true;
}

bool infinityBoard::undo_move(const bgf::Move<char>& move) {
    (void)move;
    return false;
}

std::unique_ptr<bgf::Board<char>> infinityBoard::clone() const {
    return std::make_unique<infinityBoard>(*this);
}

std::vector<bgf::Move<char>> infinityBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (symbol != 'X' && symbol != 'O') {
        return moves;
    }

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == BLANK) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

char infinityMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int infinityMinimaxPlayer::evaluate(const infinityBoard& sim, int depth) const {
    if (sim.checkwin(this->symbol)) return 100 + depth;
    if (sim.checkwin(opponent_symbol())) return -100 - depth;

    int score = 0;
    const auto& grid = sim.get_board_matrix();
    char opp = opponent_symbol();

    auto score_line = [&](char a, char b, char c) {
        int mine = (a == this->symbol) + (b == this->symbol) + (c == this->symbol);
        int theirs = (a == opp) + (b == opp) + (c == opp);
        if (mine == 2 && theirs == 0) score += 3;
        if (theirs == 2 && mine == 0) score -= 3;
    };

    for (int i = 0; i < 3; ++i) {
        score_line(grid[i][0], grid[i][1], grid[i][2]);
        score_line(grid[0][i], grid[1][i], grid[2][i]);
    }
    score_line(grid[0][0], grid[1][1], grid[2][2]);
    score_line(grid[0][2], grid[1][1], grid[2][0]);

    return score;
}

int infinityMinimaxPlayer::minimax(infinityBoard sim, int depth, bool is_maximizing) const {
    if (sim.checkwin(this->symbol) || sim.checkwin(opponent_symbol()) || depth == 0) {
        return evaluate(sim, depth);
    }

    char turn_sym = is_maximizing ? this->symbol : opponent_symbol();
    auto moves = sim.get_valid_moves(turn_sym);
    if (moves.empty()) {
        return evaluate(sim, depth);
    }

    if (is_maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const auto& move : moves) {
            infinityBoard next = sim;
            if (next.update_board(move)) {
                best = std::max(best, minimax(next, depth - 1, false));
            }
        }
        return best;
    } else {
        int best = std::numeric_limits<int>::max();
        for (const auto& move : moves) {
            infinityBoard next = sim;
            if (next.update_board(move)) {
                best = std::min(best, minimax(next, depth - 1, true));
            }
        }
        return best;
    }
}

std::optional<bgf::Move<char>> infinityMinimaxPlayer::choose_move() {
    const auto* real_board = dynamic_cast<const infinityBoard*>(this->get_board_ptr());
    if (!real_board) return std::nullopt;

    auto moves = real_board->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : moves) {
        infinityBoard next = *real_board;
        if (!next.update_board(move)) continue;

        int score = minimax(next, MAX_DEPTH - 1, false);
        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

infinityConsoleUI::infinityConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> infinityConsoleUI::setup_players() 
{
    auto create_player = [this](const std::string& label , char symbol) -> std::shared_ptr <bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            case bgf::PlayerType::AI:
                return std::make_shared<infinityMinimaxPlayer>(name, symbol);
            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<char>>(name, symbol, type);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> infinityConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
