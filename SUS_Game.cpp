#include "SUS_Game.h"
#include <algorithm>
#include <limits>

SUSBoard::SUSBoard(): bgf::Board<char>(3, 3, BLANK) {}

bool SUSBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    else if(sym != 'S' && sym != 'U') {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    int count = check_sus(move);
    if (count > 0) { award_points(sym == 'S' ? playerS : playerU , count); }
    return true;
}

bool SUSBoard::is_win(const bgf::Player<char> &player) const
{
    if (n_moves < 9 || playerS == nullptr || playerU == nullptr) return false; // Minimum moves to win is 9.
    if (player.get_symbol() == 'S') {
        return playerS-> get_points() > playerU-> get_points();
    }
    else return playerU-> get_points() > playerS-> get_points();
    
}

bool SUSBoard::is_lose(const bgf::Player<char> &player) const
{
    return n_moves >= 9 && !is_win(player) && !is_draw(player);
}

bool SUSBoard::is_draw(const bgf::Player<char> &player) const
{
    return n_moves >= 9 && playerS != nullptr && playerU != nullptr && playerS-> get_points() == playerU-> get_points();
}

int SUSBoard::check_sus(const bgf::Move<char> &move) const
{
    int x = move.get_x();
    int y = move.get_y();

    int count = 0;
    auto is_sus = [](char a, char b, char c){
        return (a == 'S' && b == 'U' && c == 'S');
    };
    // Check the row.
    if (is_sus (board[x][0], board[x][1], board[x][2])) {
        count++;
    }
    // Check the column.
    if (is_sus (board[0][y], board[1][y], board[2][y])) {
        count++;
    }
    // check the diagonals.
    if (x == y && is_sus (board[0][0], board[1][1], board[2][2])) {
        count++;
    }
    if (x + y == 2 && is_sus (board[0][2], board[1][1], board[2][0])) {
        count++;
    }
    return count;
}

void SUSBoard::award_points(SUSPlayer* player, const int points)
{
    if (player == nullptr) return;
    player-> set_points(player-> get_points() + points);

}

bool SUSBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK) return false;

    char placed = board[x][y];
    int gained = check_sus(move);
    if (gained > 0) {
        SUSPlayer* p = (placed == 'S') ? playerS : playerU;
        if (p) p->set_points(p->get_points() - gained);
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (symbol != 'S' && symbol != 'U') return moves;

    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);
    return moves;
}

// ==================== XOMinimaxPlayer ====================

SUSMinimaxPlayer::SUSMinimaxPlayer(std::string name, char symbol)
    : SUSPlayer(std::move(name), symbol, bgf::PlayerType::AI) {}

int SUSMinimaxPlayer::minimax(SUSBoard& b, int scoreS, int scoreU, bool max_turn) const {
    if (b.get_n_moves() >= 9) {
        return (symbol == 'S') ? (scoreS - scoreU) : (scoreU - scoreS);
    }

    char turn = max_turn ? symbol : opp();
    std::vector<bgf::Move<char>> moves = b.get_valid_moves(turn);
    if (moves.empty()) {
        return (symbol == 'S') ? (scoreS - scoreU) : (scoreU - scoreS);
    }

    int best = max_turn ? std::numeric_limits<int>::min() : std::numeric_limits<int>::max();

    for (const auto& move : moves) {
        b.update_board(move);
        int gained = b.check_sus(move);
        int nextS = scoreS + (move.get_symbol() == 'S' ? gained : 0);
        int nextU = scoreU + (move.get_symbol() == 'U' ? gained : 0);

        int val = minimax(b, nextS, nextU, !max_turn);
        b.undo_move(move);

        best = max_turn ? std::max(best, val) : std::min(best, val);
    }

    return best;
}

std::optional<bgf::Move<char>> SUSMinimaxPlayer::choose_move() {
    const auto* real_board = dynamic_cast<const SUSBoard*>(boardPtr);
    if (!real_board || !real_board->get_playerS() || !real_board->get_playerU()) {
        return std::nullopt;
    }

    std::unique_ptr<bgf::Board<char>> cloned = real_board->clone();
    auto* sim = dynamic_cast<SUSBoard*>(cloned.get());
    if (!sim) return std::nullopt;

    // Detach player pointers on the simulated board so search only tracks integer scores
    sim->set_players(nullptr, nullptr);

    int baseS = real_board->get_playerS()->get_points();
    int baseU = real_board->get_playerU()->get_points();

    std::vector<bgf::Move<char>> candidates = sim->get_valid_moves(symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim->update_board(move);
        int gained = sim->check_sus(move);
        int nextS = baseS + (move.get_symbol() == 'S' ? gained : 0);
        int nextU = baseU + (move.get_symbol() == 'U' ? gained : 0);

        int score = minimax(*sim, nextS, nextU, false);
        sim->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== SUSConsoleUI ====================

// we don't need to call the base constructor explicitly since it has a default value, but we do it for clarity.
// we can skip this line because the SUSConsoleUI constructor doesn't need to do anything special beyond what the base class does.
//and the base constructor already gets called automatically when we instantiate SUSConsoleUI object. but we write this line for clarity.
SUSConsoleUI::SUSConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() 
{
    auto create_player = [this](const std::string& label , char symbol) -> std::shared_ptr <bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<SUSRandomPlayer>(name, symbol);
            case bgf::PlayerType::AI:
                return std::make_shared<SUSMinimaxPlayer>(name, symbol);
            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<SUSPlayer>(name, symbol, type);
        }
    };

    return {
        create_player("Player S", 'S'),
        create_player("Player U", 'U')
    };
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char> &player)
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
