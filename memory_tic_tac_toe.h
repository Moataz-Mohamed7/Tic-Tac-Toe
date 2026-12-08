#pragma once
#include "BoardGame_Framework.h"
class memory_tic : public bgf::Board<char>{
protected:
    bool oddturn = true;
    static constexpr char BLANK = ' ';
    static constexpr char HIDDEN = '?';
public:
    memory_tic();//constructor

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<std::vector<char>> get_display_matrix() const override; //mandatory for the hidden stuff
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

};


class mem_ConsoleUI : public bgf::ConsoleUI<char> {
public:
    mem_ConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

