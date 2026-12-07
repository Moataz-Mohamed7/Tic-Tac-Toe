#include "numerical_tic_tac_toe.h"
#include <iostream>
#include <limits>


numerical_tic_tac_toe::numerical_tic_tac_toe()
    : bgf::Board<char>(3, 3, BLANK) {
}
bool numerical_tic_tac_toe::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();
// check if the cell is empty before placing the symbol , if not return false
    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    
    // check if the symbol is valid(either 1 to 9) if not return false
    if(sym < '1' || sym > '9'){
        return false;
    }
    // check if the number is already used
    if(usedNumbers[sym - '0']){
        return false;
    }
    
   bool is_odd = (sym - '0') % 2 == 1; // true if the number is odd
   if(is_odd != oddturn) {             // not this player's turn
      return false;
   }

    board[x][y] = sym ;
    usedNumbers[sym - '0'] = true;
    oddturn = !oddturn; // switch turns between odd and even players
    ++n_moves;
    return true;
}
std::vector<bgf::Move<char>> numerical_tic_tac_toe::get_valid_moves(char symbol) const{
    std::vector<bgf::Move<char>> valid_moves;
    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < columns; ++y) {

            if (board[x][y] == BLANK) {
                 for (int num = 1; num <= 9; ++num) {
                 // The number must be unused and match the player's parity
                 // (symbol '1' = odd numbers, symbol '2' = even numbers) 

                 if (!usedNumbers[num] && ((symbol == '1' && num % 2 != 0) || (symbol == '2' && num % 2 == 0))) {
                    valid_moves.emplace_back(x, y, static_cast<char>('0' + num)); // so add it in the list
                 }
             }
          }
        }
    } 
    return valid_moves;
}
bool numerical_tic_tac_toe::is_win(const bgf::Player<char>& player) const
{
    auto is_15=[](char a, char b , char c){ //  return true if the three cells are filled and their sum is 15
        return (a!=BLANK && b!=BLANK && c!=BLANK && (a -'0' + b -'0' + c -'0' == 15 )) ;
    };

    for(int i=0 ; i<3 ;++i){
     if(is_15(board[i][0], board[i][1], board[i][2] )|| is_15(board[0][i], board[1][i], board[2][i]) ) {
        return true;  // check rows and columns if any of them has a sum of 15
     }
    }

    if(is_15(board[0][0] , board[1][1], board[2][2]) || is_15(board[0][2] , board[1][1] , board[2][0]) ) {
        return true; // check diagonals if any of them has a sum of 15
    }
    
    return false;
}
bool numerical_tic_tac_toe::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}
numerical_ConsoleUI::numerical_ConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> numerical_ConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        
         while (type == bgf::PlayerType::AI) {
           display_message("Smart AI is not available for this game. Please choose again.");
           type = prompt_player_type(label);
}

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player 1 (Odd)" , '1'),
        create_player("Player 2 (Even)", '2')
    };
}

std::optional<bgf::Move<char>> numerical_ConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int row, col, num;

    int odd_or_even = (player.get_symbol() == '1') ? 1 : 0; // 1 = this player uses odd numbers , 0 = this player uses even numbers
    std::string number_type =(odd_or_even == 1 ) ? "Odd" : "Even";

    std::cout << "\n" << player.get_name() << " (" << number_type
    << "), enter two numbers for row and column (from 0 to 2) and a number (from 1 to 9): ";

    while (!(std::cin >> row >> col >> num) || row < 0 || row > 2 || col < 0 || col > 2 
              ||  num < 1 || num > 9 || num % 2 != odd_or_even ) { // if symbol = '1' -> odd_or_even = 1 (odd player)-> num must be odd
                                                                     //if player enters an even number -> num % 2 ! (0)= odd_or_even (1) so it is an invalid input he must enter an odd number
        std::cin.clear(); 
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2 for row and column, and an" << number_type 
                  << " number between 1 and 9: ";
    }

    return bgf::Move<char>(row, col, static_cast<char>('0' + num));
}




