#include "Word_Tic_Tac_Toe.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>

Word_TicTacToe_board::Word_TicTacToe_board()
    : bgf::Board<char>(3, 3, BLANK) {
    load_dictionary("dic.txt");
}

bool Word_TicTacToe_board::is_valid_word(const std::string& word) const {
    return dictionary.find(word) != dictionary.end();
}

void Word_TicTacToe_board::load_dictionary(const std::string& filename) {
    std::ifstream file(filename);

    if (!file) {
        throw std::runtime_error(filename + " not found");
    }

    std::string word;

    while (file >> word) {
        if (word.size() != 3) { // we only need 3-letter words
            continue;
        }

        for (size_t i = 0; i < word.size(); i++) {
            word[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(word[i])));
        }

        dictionary.insert(word);
    }

    if (dictionary.empty()) {
        throw std::runtime_error(filename + " has no 3-letter words");
    }
}

bool Word_TicTacToe_board::is_word(char a, char b, char c) const {
    std::string word(3, ' ');
    word[0] = a;
    word[1] = b;
    word[2] = c;
    return is_valid_word(word);
}

bool Word_TicTacToe_board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || !std::isalpha(static_cast<unsigned char>(sym))) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

std::vector<bgf::Move<char>> Word_TicTacToe_board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve((9 - n_moves) * 26);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                for (char letter = 'A'; letter <= 'Z'; ++letter) {
                    moves.emplace_back(i, j, letter);
                }
            }
        }
    }
    return moves;
}

bool Word_TicTacToe_board::is_win(const bgf::Player<char>& player) const {
    for (int i = 0; i < 3; ++i) {
        if ((is_word(board[i][0], board[i][1], board[i][2]) && board[i][0]) ||
            (is_word(board[0][i], board[1][i], board[2][i]) && board[0][i])) {
            return true;
        }
    }

    return (is_word(board[0][0], board[1][1], board[2][2])) ||
           (is_word(board[0][2], board[1][1], board[2][0]));
}

bool Word_TicTacToe_board::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> Word_TicTacToe_board::clone() const {
    return std::make_unique<Word_TicTacToe_board>(*this);
}

bool Word_TicTacToe_board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

WordSmartPlayer::WordSmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char WordSmartPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

std::optional<bgf::Move<char>> WordSmartPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    std::vector<bgf::Move<char>> safe_moves;

    for (const auto& move : candidates) {
        sim_board->update_board(move);

        // 1) Check if the current player wins with this move
        if (sim_board->is_win(self_probe)) {
            sim_board->undo_move(move);
            return move;
        }

        // 2) Check if the opponent can win after this move
        bool opponent_can_win = false;
        for (const auto& reply : sim_board->get_valid_moves(opponent_symbol())) {
            sim_board->update_board(reply);
            bool wins = sim_board->is_win(opp_probe);
            sim_board->undo_move(reply);
            if (wins) {
                opponent_can_win = true;
                break;
            }
        }

        sim_board->undo_move(move);

        if (!opponent_can_win)
            safe_moves.push_back(move);
    }

    // 3) If there are safe moves, choose one randomly; otherwise, choose from all candidates
    const auto& pool = safe_moves.empty() ? candidates : safe_moves;
    std::uniform_int_distribution<int> dist(0, static_cast<int>(pool.size()) - 1);
    return pool[dist(rng)];
}

Word_TicTacToe_ConsoleUI::Word_TicTacToe_ConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Word_TicTacToe_ConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<WordSmartPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player 1", 'X'),
        create_player("Player 2", 'O')
    };
}

std::optional<bgf::Move<char>> Word_TicTacToe_ConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2), and a letter: ";

    while (!(std::cin >> x >> y >> letter) || !(std::isalpha(static_cast<unsigned char>(letter))) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2, followed by a letter: ";
    }
    letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
    return bgf::Move<char>(x, y, letter);
}
