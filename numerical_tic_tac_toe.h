#pragma once
 
#include "BoardGame_Framework.h" 
#include <array>
#include <memory>
#include <optional>
#include <vector>

class numerical_tic_tac_toe : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    bool usedNumbers[10]={}; // Array to track used numbers from 1 to 9
    bool oddturn = true; // True if it's odd player's turn, false for even player

public:
    numerical_tic_tac_toe();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
class numerical_ConsoleUI : public bgf::ConsoleUI<char> {
public:
    numerical_ConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};