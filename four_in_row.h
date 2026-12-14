#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <optional>
#include <string>
#include <vector>
#include <memory>

// we don't need this class but we did for clarity just to show that this player is a four in row player. 
class four_in_row_Player : public bgf::Player<char> {
public:   
    four_in_row_Player(std::string name, char symbol, bgf::PlayerType type)
        : bgf::Player<char>(std::move(name), symbol, type){};
};

class four_in_row_Board : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    int positions[7] = {5, 5, 5, 5, 5, 5, 5}; // Lowest open row per column (5 = bottom)

public:
    four_in_row_Board();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool undo_move(const bgf::Move<char>& move) override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;

    bool has_four_in_row(char sym) const;
    int evaluate_board(char ai_sym) const;
    bool is_full() const { return n_moves >= rows * columns; }
};

class four_in_row_MinimaxPlayer : public bgf::Player<char> {
private:
    static constexpr int MAX_DEPTH = 4;

    int minimax(four_in_row_Board& sim, int depth, int alpha, int beta, bool ai_turn) const;

public:
    four_in_row_MinimaxPlayer(std::string name, char symbol)
        : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

    std::optional<bgf::Move<char>> choose_move() override;
};


class four_in_row_ConsoleUI : public bgf::ConsoleUI<char> {
public:
    four_in_row_ConsoleUI();
    
    std::array<std::shared_ptr<bgf::Player<char>> , 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;

};
