#pragma once 

#include "BoardGame_Framework.h"
#include <array>
#include <optional>
#include <string>
#include <vector>
#include <random>
#include <queue>
#include <memory>
#include <utility>
#include <stdexcept>

class infinityBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    std::queue<bgf::Move<char>> lastmoves;

public:
    infinityBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool checkwin (const char sym) const;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool remove_from_board(const bgf::Move<char>& move);

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    // manipulation methods for the queue.
    const std::queue<bgf::Move<char>>& get_lastmoves() const { return lastmoves; } // if we needed it.
    bgf::Move<char> get_front() const{
        if (lastmoves.empty()) { throw std::runtime_error("Queue is empty");} // we have to check before returning so no errors occur.

        return lastmoves.front();
    }
    bool add_to_queue (const bgf::Move<char>& move){ 
        lastmoves.push(move);
        return true; 
    }
    bool pop_from_queue ();
};

class infinityMinimaxPlayer : public bgf::Player<char> {
private:
    static constexpr int MAX_DEPTH = 4;

    char opponent_symbol() const;
    int evaluate(const infinityBoard& sim, int depth) const;
    int minimax(infinityBoard sim, int depth, bool is_maximizing) const;

public:
    infinityMinimaxPlayer(std::string name, char symbol)
        : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

    std::optional<bgf::Move<char>> choose_move() override;
};


class infinityConsoleUI : public bgf::ConsoleUI<char> {
public:
    infinityConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};