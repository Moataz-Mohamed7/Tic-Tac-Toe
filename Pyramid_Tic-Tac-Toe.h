#pragma once // preprocessor directive (avoiding redefinition)

#include "BoardGame_Framework.h" //header 
#include <array>  // used in 2 players array 
#include <memory> // for unique (clone() function) and shared (players) pointers
#include <optional> // to be able to return move
#include <string> // for names and messages
#include <vector> // to store valid moves

class BoardPyramid : public bgf::Board<char> {  // this class inherits from abstract class board
private:
    static constexpr char BLANK = ' '; //character representing an empty cell, constexpr is known while compiling
    static constexpr char invalid = '#'; //character representing an invalid cell
public: 
    BoardPyramid(); // initiate an empty matrix ready to play on
    bool update_board(const bgf::Move<char>& move) override; // check valid moves
    bool undo_move(const bgf::Move<char>& move) override; //very important for minimax to test
    bool is_win(const bgf::Player<char>& player) const override; // checks if the player aligned 3 symbols in a row, column, or diagonal
    bool is_draw(const bgf::Player<char>& player) const override; // checks if the game ended in a draw 

    std::unique_ptr<bgf::Board<char>> clone() const override; // creates a deep copy of the current board state for  AI simulation
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override; // generates all valid moves for a given player symbol
};

class BoardPyramidConsoleUI : public bgf::ConsoleUI<char> { // this class inherits from ConsoleUI class 
public:
    BoardPyramidConsoleUI(); //initializes the console UI with game title
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override; // asks user for name and type (AI, Random, Human)
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override; // reads target row and column coordinates from a human player 
};

class BoardPyramidMinimaxPlayer : public bgf::Player<char> {
private:
    int max_depth; // maximum depth to bound the game tree search

    int evaluate_board(const bgf::Board<char>& board, char ai_sym, char opp_sym) const; // scores board control if depth limit is reached
    int minimax(bgf::Board<char>& board, int depth, int alpha, int beta, bool is_maximizing, char ai_sym, char opp_sym) const; // recursive search with alpha-beta pruning

public:
    BoardPyramidMinimaxPlayer(const std::string& name, char symbol, int depth = 9); // depth = 9 searches the entire game tree (unbeatable)
    std::optional<bgf::Move<char>> choose_move() override; // clones the board and picks the optimal move
};
  