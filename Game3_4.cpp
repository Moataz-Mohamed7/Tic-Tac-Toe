#include "Game3_4.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <cctype>
#include <random>
#include <fstream>
#include <stdexcept>


Five_FiveTactoe_board::Five_FiveTactoe_board()
    : bgf::Board<char>(5, 5, BLANK) {
}
bool Five_FiveTactoe_board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) ) {
        return false;
    }
    // check if the cell is empty before placing the symbol , if not return false
    if(get_cell(x,y)!=BLANK){
        return false;
    }
    // check if the symbol is valid(either X or O) if not return false
    if(sym !='X' && sym !='O'){
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}
bool Five_FiveTactoe_board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}
bool Five_FiveTactoe_board::has_sequence(int r1, int c1, int r2, int c2, int r3, int c3, char symbol) const
// check if the three cells are in bounds and contain the same symbol
{
    return  in_bounds(r1, c1)  &&  in_bounds(r2, c2)  &&  in_bounds(r3, c3)
         && get_cell(r1, c1) == symbol
         && get_cell(r2, c2) == symbol
         && get_cell(r3, c3) == symbol;
}


int Five_FiveTactoe_board::countSequences( char symbol) const
{
    int count = 0;

    for (int i = 0; i < get_rows(); i++)
    {
        for (int j = 0; j < get_columns(); j++)
        {
            if (get_cell(i, j) != symbol)
                continue;
// check all possible sequences in all directions (horizontal, vertical, diagonal, anti-diagonal) starting from the current cell
if (has_sequence(i, j,  i, j + 1,  i, j + 2,  symbol))          count++;        // if there is a horizontal sequence of three equal symbols starting from (i,j)
if (has_sequence(i, j,  i + 1, j,  i + 2, j,  symbol))          count++;        // check also in vertical direction
if (has_sequence(i, j,  i + 1, j + 1,  i + 2, j + 2,  symbol))  count++;        // and in diagonal
if (has_sequence(i, j,  i + 1, j - 1,  i + 2, j - 2,  symbol))  count++;        // and in anti-diagonal
                
}
    }
    return count;
}

char Five_FiveTactoe_board::opponent_of(char symbol) const
{
    if (symbol == 'X')
        return 'O';
    return 'X';
}
// determines if the current player has more sequences than the opponent, less, or equal
int Five_FiveTactoe_board::compareSequences(char symbol) const
{


           int playerseq = countSequences(symbol);
           int opponentseq = countSequences(opponent_of(symbol));
          if(playerseq > opponentseq) // if the current player has more sequences than the opponent, return 1
            return 1;

          else if(playerseq < opponentseq) // if the current player has fewer sequences than the opponent, return -1
            return -1;

          else // if the current player has equal sequences to the opponent, return 0
            return 0;
}

bool Five_FiveTactoe_board::is_win(const bgf::Player<char>& player) const
{
if(n_moves != TOTAL_MOVES)
    {
        return false; // If the board is not full, there can't be a win
    }
    return compareSequences(player.get_symbol() ) == 1; // check if the current player has more sequences than opponent
    
 
    
}
bool Five_FiveTactoe_board::is_lose(const bgf::Player<char>& player) const
{
if(n_moves != TOTAL_MOVES)
    {
        return false; // If the board is not full, there can't be a win
    }
    return compareSequences(player.get_symbol() ) == -1; // check if the current player has fewer sequences than the opponent
    
}
bool Five_FiveTactoe_board::is_draw(const bgf::Player<char>& player) const 
{
if(n_moves != TOTAL_MOVES)
    {
        return false; 
    }
    return compareSequences(player.get_symbol() )== 0; // check if the current player has equal sequences to the opponent
}
std::unique_ptr<bgf::Board<char>> Five_FiveTactoe_board::clone() const {
    return std::make_unique<Five_FiveTactoe_board>(*this);
}

std::vector<bgf::Move<char>> Five_FiveTactoe_board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

FiveMinimaxPlayer::FiveMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char FiveMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int FiveMinimaxPlayer::minimax(Five_FiveTactoe_board& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);


    if (sim_board.is_win(self_probe))  return 10000; // if the current player wins, return a high positive score
    if (sim_board.is_lose(self_probe)) return -10000; // if the current player loses, return a high negative score
    if (sim_board.is_draw(self_probe)) return 0; // if the game is a draw, return 0

    // 2) if we reached the maximum depth, return the value of the board based on the number of sequences for each player
    if (depth == MAX_DEPTH) { // if we reached the maximum depth, return the value of the board based on the number of sequences for each player
        return sim_board.countSequences(this->symbol)
             - sim_board.countSequences(opponent_symbol());
    }

    // 3) try all possible moves and return the best score for the current player
    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    // if it's the opponent's turn, we want to minimize the score for the current player
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> FiveMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    // copy the board to simulate moves without affecting the actual game state
    std::unique_ptr<bgf::Board<char>> clone = board->clone();

    // dynamic_cast the clone to Five_FiveTactoe_board to access its specific methods
    Five_FiveTactoe_board* sim_board = dynamic_cast<Five_FiveTactoe_board*>(clone.get());
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

// 4) for each valid move, simulate the move and call minimax to get the score for that move
    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 1, false);   // start depth from 1 since we already made a move
        sim_board->undo_move(move);

        // Update the best move if the current score is better than the best score found so far
        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}
Five_FiveTactoe_ConsoleUI::Five_FiveTactoe_ConsoleUI()
    : bgf::ConsoleUI<char>(5) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Five_FiveTactoe_ConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<FiveMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> Five_FiveTactoe_ConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

Word_TicTacToe_board::Word_TicTacToe_board()
    : bgf::Board<char>(3, 3, BLANK) {
        load_dictionary("dic.txt");
}

bool Word_TicTacToe_board::is_valid_word(const std::string& word) const {
    return dictionary.find(word) != dictionary.end(); // check if the word is in the dictionary
}



    void Word_TicTacToe_board::load_dictionary(const std::string& filename)
{
    std::ifstream file(filename);

    if (!file) {
        throw std::runtime_error(filename + " not found");
    }

    std::string word;

    while (file >> word) {
        if (word.size() != 3) {   // we only need 3-letter words
            continue;
        }

        for (size_t i = 0; i < word.size(); i++) { // convert each character to uppercase to ensure case-insensitive comparison
            word[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(word[i])));
        }

        dictionary.insert(word);
    }

    if (dictionary.empty()) {  
        throw std::runtime_error(filename + " has no 3-letter words");
    }
}

bool Word_TicTacToe_board::is_word(char a , char b , char c) const { // check if the three characters form a valid word
    std::string word(3, ' ');
    word[0] = a;
    word[1] = b;
    word[2] = c;
    return is_valid_word(word); // check if the word is in the dictionary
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
    moves.reserve(9 - n_moves);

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
        if ((is_word(board[i][0], board[i][1], board[i][2]) && board[i][0] ) ||   // check if the row forms a valid word
            (is_word(board[0][i], board[1][i], board[2][i]) && board[0][i] )) {   // check if the column forms a valid word
            return true;
        }
    }

    return (is_word(board[0][0] , board[1][1], board[2][2])) || //check if the diagonal from top-left to bottom-right forms a valid word
        (is_word(board[0][2] , board[1][1], board[2][0]));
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
    const bgf::Board<char>* board = this->get_board_ptr(); // Get the current board state
    if (!board) return std::nullopt; // If the board pointer is null, return no move

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone(); // Clone the board to simulate moves without affecting the actual game state
    if (!sim_board) return std::nullopt;

    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI); // Create a temporary player object to represent the current player
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN); // Create a temporary player object to represent the opponent

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol); // Get all valid moves for the current player
    if (candidates.empty()) return std::nullopt;

    std::vector<bgf::Move<char>> safe_moves;   // Store moves that do not allow the opponent to win immediately

    for (const auto& move : candidates) { // Simulate each candidate move
        sim_board->update_board(move); // Apply the move to the simulated board

        // 1) Check if the current player wins with this move
        if (sim_board->is_win(self_probe)) {
            sim_board->undo_move(move);
            return move;
        }

        // 2) Check if the opponent can win after this move
        bool opponent_can_win = false;
        for (const auto& reply : sim_board->get_valid_moves(opponent_symbol())) {
            sim_board->update_board(reply); // Simulate the opponent's reply
            bool wins = sim_board->is_win(opp_probe); // Check if the opponent wins with this reply
            sim_board->undo_move(reply); // Undo the opponent's move to restore the simulated board state
            if (wins) {
                opponent_can_win = true;
                break;
            }
        }

        sim_board->undo_move(move); // Undo the move to restore the simulated board state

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