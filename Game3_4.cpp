#include "Game3_4.h"
#include <algorithm>
#include <iostream>
#include <limits>


Five_FiveTactoe_board::Five_FiveTactoe_board()
    : bgf::Board<char>(5, 5, BLANK) {
}
bool Five_FiveTactoe_board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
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
int Five_FiveTactoe_board::countSequences(const bgf::Board<char>& board, char symbol) const
{
    int count = 0;

    for (int i = 0; i < board.get_rows(); i++)
    {
        for (int j = 0; j < board.get_columns(); j++)
        {
            if (board.get_cell(i, j) != symbol)
                continue;

            // Row (Right)
            if (board.in_bounds(i, j + 2) &&   // check if cell(i,j+2) still exits in the boundries of the board
                board.get_cell(i, j + 1) == symbol &&
                board.get_cell(i, j + 2) == symbol)
            {
                count++; // if cell(i,j+1) and cell(i,j+2) 
            }             //are equal to the symbol so we have a sequence of 3 symbols in a row so we need to increament the counter

            // Column (Down)
            if (board.in_bounds(i + 2, j) &&
                board.get_cell(i + 1, j) == symbol &&
                board.get_cell(i + 2, j) == symbol)
            {
                count++;
            }

            // Diagonal
            if (board.in_bounds(i + 2, j + 2) &&
                board.get_cell(i + 1, j + 1) == symbol &&
                board.get_cell(i + 2, j + 2) == symbol)
            {
                count++;
            }

            // Anti-diagonal // row increase by 1 and column decrease by 1
            if (board.in_bounds(i + 2, j - 2) &&
                board.get_cell(i + 1, j - 1) == symbol &&
                board.get_cell(i + 2, j - 2) == symbol)
            {
                count++;
            }
        }
    }

    return count;
}
int Five_FiveTactoe_board::compareSequences(const bgf::Board<char>& board, char symbol) const
{
char sym, opponentsym;
     if(sym == 'X')
           opponentsym ='O';
      else
           opponentsym ='X';

           int playerseq = countSequences(board, sym);
           int opponentseq = countSequences(board, opponentsym);
          if(playerseq > opponentseq)
            return 1;

          else if(playerseq < opponentseq)
            return -1;

          else
            return 0;
}

bool Five_FiveTactoe_board::is_win(const bgf::Player<char>& player) const
{
if(n_moves != 24)
    {
        return false; // If the board is not full, there can't be a win
    }
    return compareSequences(*this, player.get_symbol() ) == 1; // check if the current player has more sequences than opponent
    
 
    
}
bool Five_FiveTactoe_board::is_lose(const bgf::Player<char>& player) const
{
if(n_moves != 24)
    {
        return false; // 
    }
    return compareSequences(*this, player.get_symbol() ) == -1; // check if the current player has fewer sequences than the opponent
    
}
bool Five_FiveTactoe_board::is_draw(const bgf::Player<char>& player) const 
{
if(n_moves != 24)
    {
        return false; 
    }
    return compareSequences(*this, player.get_symbol() )== 0; // check if the current player has equal sequences to the opponent
}
