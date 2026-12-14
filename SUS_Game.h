#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <optional>
#include <string>
#include <vector>
#include <random>

class SUSPlayer : public bgf::Player<char> {
private:
    int points;
public:
    SUSPlayer(std::string name, char symbol, bgf::PlayerType type)
        : bgf::Player<char>(std::move(name), symbol, type), points(0) {};

    int get_points() const { return points; }
    void set_points(int p) { points = p; }


};

class SUSBoard : public bgf::Board<char> {
    private: 
    static constexpr char BLANK = ' ';
    SUSPlayer *playerS = nullptr;
    SUSPlayer *playerU = nullptr;
    public: 
    SUSBoard();
    
    bool update_board(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_lose(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;
    bool undo_move(const bgf::Move<char>& move) override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;

    // New methods for SUS game.
    int check_sus(const bgf::Move<char> &move) const;
    void award_points(SUSPlayer *player, const int points);
    
    // Getters & Setters for playerS and playerU if we need them. 
    SUSPlayer* get_playerS() const { return playerS; }
    SUSPlayer* get_playerU() const { return playerU; }
    void set_players(SUSPlayer* s, SUSPlayer* u) { playerS = s; playerU = u; }
    
};


class SUSMinimaxPlayer : public SUSPlayer {
private:
    char opp() const { return symbol == 'S' ? 'U' : 'S'; }
    int minimax(SUSBoard& b, int scoreS, int scoreU, bool max_turn) const;

public:
    SUSMinimaxPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class SUSRandomPlayer : public SUSPlayer {
private:
    std::mt19937 rng{ std::random_device{}() };

public:
    SUSRandomPlayer(std::string name, char symbol)
        : SUSPlayer(std::move(name), symbol, bgf::PlayerType::RANDOM) {}

    std::optional<bgf::Move<char>> choose_move() override {
        const bgf::Board<char>* board = this->get_board_ptr();
        if (!board) return std::nullopt;

        std::vector<bgf::Move<char>> moves = board->get_valid_moves(this->symbol);
        if (moves.empty()) return std::nullopt;

        std::uniform_int_distribution<int> dist(0, static_cast<int>(moves.size()) - 1);
        return moves[dist(rng)];
    }
};

class SUSConsoleUI : public bgf::ConsoleUI<char> {
    public:
    SUSConsoleUI();
    
    std::array<std::shared_ptr<bgf::Player<char>> , 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;

};


