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
    

   if(oddturn && (sym - '0') % 2 == 1){ // check if it's odd player's turn and the number is odd
        board[x][y] = sym;
        oddturn = false; // switch to even player's turn
    }
    else if(!oddturn && (sym - '0') % 2 == 0){ // check if it's even player's turn and the number is even
        board[x][y] = sym;
        oddturn = true; // switch to odd player's turn
    }
    else{
        return false;
    }
    usedNumbers[sym - '0'] = true;

    ++n_moves;
    return true;
}
std::vector<bgf::Move<char>> numerical_tic_tac_toe::get_valid_moves(char symbol) const{
    std::vector<bgf::Move<char>> valid_moves;
    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < columns; ++y) {

            if (board[x][y] == BLANK) {
                 for (int num = 1; num <= 9; ++num) {
                 if (!usedNumbers[num] &&
                        ((symbol == '1' && num % 2 != 0) ||
                         (symbol == '2' && num % 2 == 0))) {

                    valid_moves.emplace_back(x, y, static_cast<char>('0' + num));
                 }
             }
          }
        }
    } 
    return valid_moves;
}
bool numerical_tic_tac_toe::is_win(const bgf::Player<char>& player) const
{
    for(int i=0 ; i<3 ;++i){
     if(get_cell(i,0)!=BLANK && get_cell(i,1)!=BLANK && get_cell(i,2)!=BLANK){ 
        if(get_cell(i,0)-'0' + get_cell(i,1)-'0'+ get_cell(i,2)-'0' == 15){ // check if the sum of the numbers in the row is 15
            return true;
        }
    }
    if(get_cell(0,i)!=BLANK && get_cell(1,i)!=BLANK && get_cell(2,i)!=BLANK){
        if(get_cell(0,i)-'0' + get_cell(1,i)-'0'+ get_cell(2,i)-'0' == 15){ // check if the sum of the numbers in the column is 15
            return true;
        }
    }
    
}
       if(get_cell(0,0)!=BLANK && get_cell(1,1)!=BLANK && get_cell(2,2)!=BLANK){
        if(get_cell(0,0)-'0' + get_cell(1,1)-'0'+ get_cell(2,2)-'0' == 15){ // check if the sum of the numbers in the diagonal is 15
            return true;
        }
    }
       
        if(get_cell(0,2)!=BLANK && get_cell(1,1)!=BLANK && get_cell(2,0)!=BLANK){
            if(get_cell(0,2)-'0' + get_cell(1,1)-'0'+ get_cell(2,0)-'0' == 15){ // check if the sum of the numbers in the anti-diagonal is 15
                return true;
            }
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
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter two numbers for row and column (from 0 to 2) and a number (from 1 to 9): ";

    while (!(std::cin >> row >> col >> num) || row < 0 || row > 2 || col < 0 || col > 2 
              ||  num < 1 || num > 9 ||
              (player.get_symbol() == '1' && num % 2 == 0) ||
              (player.get_symbol() == '2' && num % 2 != 0)){
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2 for row and column, and a valid number between 1 and 9: ";
    }

    return bgf::Move<char>(row, col, static_cast<char>('0' + num));
}




