#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <random>
#include <string>
#include <unordered_set>
#include <vector>

class Word_TicTacToe_board : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    std::unordered_set<std::string> dictionary;
    bool is_valid_word(const std::string& word) const;
    void load_dictionary(const std::string& filename);
    bool is_word(char a, char b, char c) const;
public:
    Word_TicTacToe_board();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class WordSmartPlayer : public bgf::Player<char> {
private:
    std::mt19937 rng{ std::random_device{}() };
    char opponent_symbol() const;

public:
    WordSmartPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class Word_TicTacToe_ConsoleUI : public bgf::ConsoleUI<char> {
public:
    Word_TicTacToe_ConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
