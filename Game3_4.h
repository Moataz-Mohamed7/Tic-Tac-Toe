#pragma once
 
#include "BoardGame_Framework.h" 
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include <unordered_set>
#include <fstream>

class Five_FiveTactoe_board : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    char opponent_of(char symbol) const;

static constexpr int TOTAL_MOVES = 24;
public:
    Five_FiveTactoe_board();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool has_sequence(int r1, int c1, int r2, int c2, int r3, int c3, char symbol) const;
    int countSequences( char symbol) const;
    int compareSequences(char symbol) const;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class FiveMinimaxPlayer : public bgf::Player<char> {
private:
    static constexpr int MAX_DEPTH = 3;   // عدد الحركات اللي الـ AI بيفكر فيها قدام
    char opponent_symbol() const;
    int minimax(Five_FiveTactoe_board& sim_board, int depth, bool is_maximizing) const;

public:
    FiveMinimaxPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class Five_FiveTactoe_ConsoleUI : public bgf::ConsoleUI<char> {
public:
    Five_FiveTactoe_ConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};



class Word_TicTacToe_board : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    std::unordered_set<std::string> dictionary;
    bool is_valid_word(const std::string& word) const;
    void load_dictionary(const std::string& filename);
    bool is_word(char a , char b , char c) const;  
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
