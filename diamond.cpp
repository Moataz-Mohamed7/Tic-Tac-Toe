#include "diamond.h"

diamond::diamond() : bgf::Board<char>(5, 5, BLANK){
    n_moves = 0;
        //making the corners blocked shaping the diamond
    for(int i =0;i<5;i++){
        for(int j=0; j<5; j++){
            if((i == 0 && j == 0) || (i == 0 && j == 1) || (i == 1 && j == 0)||(i == 0 && j == 3)||(i == 0 && j == 4)||(i == 1 && j == 4)||(i == 3 && j == 0)||(i == 4 && j == 0)||(i == 4 && j == 1) || (i == 4 && j == 3) || (i == 3 && j == 4) || (i == 4 && j == 4)){
                board[i][j]=CORNER;
        }
    }
}}

bool diamond::update_board(const bgf::Move<char> &move) 
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();
    // validates cell status
    if ( !in_bounds(x, y) || board[x][y] != BLANK || board[x][y] == CORNER) {
        return false;
    }
    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool diamond::is_win(const bgf::Player<char> &player) const
{
    char s = player.get_symbol();

    bool row3 = false, col3 = false, diag3 = false, anti3 = false;
    bool row4 = false, col4 = false, diag4 = false, anti4 = false;

    // 1. Horizontal (rows)
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c <= 2; ++c)
            if (board[r][c] == s && board[r][c+1] == s && board[r][c+2] == s)
                row3 = true;
        for (int c = 0; c <= 1; ++c)
            if (board[r][c] == s && board[r][c+1] == s && board[r][c+2] == s && board[r][c+3] == s)
                row4 = true;
    }

    // 2. Vertical (columns)
    for (int c = 0; c < 5; ++c) {
        for (int r = 0; r <= 2; ++r)
            if (board[r][c] == s && board[r+1][c] == s && board[r+2][c] == s)
                col3 = true;
        for (int r = 0; r <= 1; ++r)
            if (board[r][c] == s && board[r+1][c] == s && board[r+2][c] == s && board[r+3][c] == s)
                col4 = true;
    }

    // 3. Main diagonal checking (\)
    for (int r = 0; r <= 2; ++r)
        for (int c = 0; c <= 2; ++c)
            if (board[r][c] == s && board[r+1][c+1] == s && board[r+2][c+2] == s)
                diag3 = true;
    for (int r = 0; r <= 1; ++r)
        for (int c = 0; c <= 1; ++c)
            if (board[r][c] == s && board[r+1][c+1] == s && board[r+2][c+2] == s && board[r+3][c+3] == s)
                diag4 = true;

    // 4. Anti-diagonal checking(/)
    for (int r = 0; r <= 2; ++r)
        for (int c = 2; c < 5; ++c)
            if (board[r][c] == s && board[r+1][c-1] == s && board[r+2][c-2] == s)
                anti3 = true;
    for (int r = 0; r <= 1; ++r)
        for (int c = 3; c < 5; ++c)
            if (board[r][c] == s && board[r+1][c-1] == s && board[r+2][c-2] == s && board[r+3][c-3] == s)
                anti4 = true;

    // Win depends a line of 3 in one direction AND a line of 4 in a different direction at same timeee
    return (row3 && (col4 || diag4 || anti4)) ||
           (col3 && (row4 || diag4 || anti4)) ||
           (diag3 && (row4 || col4 || anti4)) ||
           (anti3 && (row4 || col4 || diag4));
}


bool diamond::is_draw(const bgf::Player<char> &player) const
{
        return n_moves == 13 && !is_win(player); // all cells have symbols 
}

std::vector<bgf::Move<char>> diamond::get_valid_moves(char symbol) const
{
        std::vector<bgf::Move<char>> valid_moves;
    for(int x=0 ; x<5; x++){
        for(int y=0 ; y<5; y++){
            if(get_cell(x,y) == BLANK){
                valid_moves.emplace_back(x,y,symbol);
            }
        }
    }
    return valid_moves;
}

diamond_ConsoleUI::diamond_ConsoleUI()
{

}

std::array<std::shared_ptr<bgf::Player<char>>, 2> diamond_ConsoleUI::setup_players()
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
        create_player("Player 1 (Odd)" , 'X'),
        create_player("Player 2 (Even)", 'O')
};}

std::optional<bgf::Move<char>> diamond_ConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int row = -1;
    int col = -1;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()<< "), enter row and column (0 to 4): ";

    while (!(std::cin >> row >> col) || row < 0 || row > 4 || col < 0 || col > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4 for row and column: ";
    }
    return bgf::Move<char>(row, col, player.get_symbol());
}
