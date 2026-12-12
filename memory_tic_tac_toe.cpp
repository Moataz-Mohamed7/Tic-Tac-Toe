#include "memory_tic_tac_toe.h"

memory_tic::memory_tic()

    : bgf::Board<char>(3, 3, BLANK){n_moves = 0;}


bool memory_tic::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();
    // validates cell status
    if ( !in_bounds(x, y) || board[x][y] != BLANK ) {
        return false;
    }
    board[x][y] = sym;
    ++n_moves;
    return true;
}
//GameEngine::run() calls get_display_matrix() to render the board on screen
std::vector<std::vector<char>> memory_tic::get_display_matrix() const
{
     std::vector<std::vector<char>>display(rows,std::vector(columns, BLANK)); //making a new board with default blank
    for (int i=0; i<rows; i++){
        for(int j=0; j<columns; j++){
            if(board[i][j] != BLANK){
                display[i][j] = HIDDEN;  //loop on every cell in original board,if not empty makes it hidden in the rendered board
            }
        }
    }
     return display;
}


bool memory_tic::is_win(const bgf::Player<char> &player) const
{
    char sympol = player.get_symbol();
    //checking every continous row/column
    for(int i =0 ; i<3; i++){
        if(get_cell(0, i) == sympol && get_cell(1, i) == sympol && get_cell(2, i) == sympol){
            return true;
        }}
    for(int i =0 ; i<3; i++){
        if(get_cell(i, 0) == sympol && get_cell(i, 1) == sympol && get_cell(i, 2) == sympol){
            return true;
        }}
    // Checking diagonals
    if (get_cell(0, 0) == sympol && get_cell(1, 1) == sympol && get_cell(2, 2) == sympol){
        return true;
    }
    if (get_cell(0, 2) == sympol && get_cell(1, 1) == sympol && get_cell(2, 0) == sympol){
        return true;
    }
    
    return false;
}



bool memory_tic::is_draw(const bgf::Player<char> &player) const
{   
    if(n_moves == 9 && ! is_win(player)){
        return true;
    }
    return false;
}



std::vector<bgf::Move<char>> memory_tic::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> valid_moves;
    for(int x=0 ; x<3; x++){
        for(int y=0 ; y<3; y++){
            if(get_cell(x,y) == BLANK){
                valid_moves.emplace_back(x,y,symbol);
            }
        }
    }
    return valid_moves;
}



mem_ConsoleUI::mem_ConsoleUI() :bgf::ConsoleUI<char>(3)
{
}



std::array<std::shared_ptr<bgf::Player<char>>, 2> mem_ConsoleUI::setup_players()
{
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


std::optional<bgf::Move<char>> mem_ConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int row = -1;
    int col = -1;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()<< "), enter row and column (0 to 2): ";

    while (!(std::cin >> row >> col) || row < 0 || row > 2 || col < 0 || col > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2 for row and column: ";
    }
    return bgf::Move<char>(row, col, player.get_symbol());
}

