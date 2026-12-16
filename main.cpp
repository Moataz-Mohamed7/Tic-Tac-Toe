#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "4x4Tic-Tac-Toe.h"
#include "Pyramid_Tic-Tac-Toe.h"
#include "SUS_Game.h"
#include "four_in_row.h"
#include "Infinity.h"
#include "numerical_tic_tac_toe.h"
#include "Five_Five_Tic_Tac_Toe.h"
#include "Word_Tic_Tac_Toe.h"
#include "memory_tic_tac_toe.h"
#include <iostream>
#include <limits>
#include <stdexcept>
#include "misere.h"
#include "diamond.h"


void play_xo();
void play_SUS();
void play_numerical_tic_tac_toe();
void play_five_five_tactoe();
void play_Word_Tactoe();
void play_mem_tic();
void play_4x4();
void play_pyramid();
void play_four_in_row();
void play_infinity();
void play_misere_tic();
void play_diamond();

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Classic X-O (3x3)\n"
            << "2. SUS (3x3)\n"
            << "3. Numerical Tic-Tac-Toe (3x3)\n"
            << "4. Five-Five Tactoe (5x5)\n"
            << "5. Word Tic-Tac-Toe (3x3)\n"
            << "6. Memory Tic-Tac-Toe (3x3)\n"
            << "7. 4x4 Tic-Tac-Toe\n"
            << "8. Pyramid Tic-Tac-Toe\n"
            << "9. Four in a row \n"
            << "10. Infinity Tic-Tac-Toe\n"
            << "11. misere Tic-Tac-Toe\n"
            << "12. diamond Tic-Tac-Toe\n"

            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1:
            play_xo();
            break;
        case 2:
            play_SUS();
            break;
        case 3:
            play_numerical_tic_tac_toe();
            break;
        case 4:
            play_five_five_tactoe();
            break;
        case 5:
            play_Word_Tactoe();
            break;
        case 6:
            play_mem_tic();
            break;
        case 7:
            play_4x4();
            break;
        case 8:
            play_pyramid();
            break;
        case 9:
            play_four_in_row();
            break;
        case 10:
            play_infinity();
            break;
        case 11:
            play_misere_tic();
            break;
        case 12:
            play_diamond();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}


void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>(); 
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();
    
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_4x4() {
    auto ui = std::make_shared<Board4x4ConsoleUI>();
    auto board = std::make_shared<Board4x4>();
    auto players = ui->setup_players();
    
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_pyramid() {
    auto ui = std::make_shared<BoardPyramidConsoleUI>();
    auto board = std::make_shared<BoardPyramid>();
    auto players = ui->setup_players();
    
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

/**
 * @brief the setup_players method returns the players in a vector of shared pointers objects
 * but we still need to give them to the board so that the board can access their points 
 * and update them when a player makes a move, so we use the .get() method to get the raw pointer from the sha_ptr object
 * and cast them to SUSPlayer* to make sure they are accutally pointing to SUSPlayers objects.   
 */
void play_SUS() {
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();
    board->set_players(dynamic_cast<SUSPlayer*>(players[0].get()), dynamic_cast<SUSPlayer*>(players[1].get()));

    bgf::GameEngine<char> game (board, players, ui);
    game.run();
}

void play_four_in_row(){
    auto ui = std::make_shared<four_in_row_ConsoleUI>();
    auto board = std::make_shared<four_in_row_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_infinity() {
    auto ui = std::make_shared<infinityConsoleUI>();
    auto board = std::make_shared<infinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical_tic_tac_toe() {
    auto ui = std::make_shared<numerical_ConsoleUI>();
    auto board = std::make_shared<numerical_tic_tac_toe>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_five_five_tactoe() {
    auto ui = std::make_shared<Five_FiveTactoe_ConsoleUI>();
    auto board = std::make_shared<Five_FiveTactoe_board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Word_Tactoe() {
    // The Word Tic-Tac-Toe game requires a dictionary file to validate words. If the file is missing, we catch the exception and display an error message.
    try {
        auto ui = std::make_shared<Word_TicTacToe_ConsoleUI>();
        auto board = std::make_shared<Word_TicTacToe_board>();
        auto players = ui->setup_players();

        bgf::GameEngine<char> game(board, players, ui);
        game.run();
    }
    catch (const std::runtime_error& e) { // Catch the exception thrown when the dictionary file is not found
        std::cout << e.what() << '\n';
    }
}

void play_mem_tic() {
    auto ui = std::make_shared<mem_ConsoleUI>();
    auto board = std::make_shared<memory_tic>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


void play_misere_tic() {
    auto ui = std::make_shared<misere_ConsoleUI>();
    auto board = std::make_shared<misere>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_diamond() {
    auto ui = std::make_shared<diamond_ConsoleUI>();
    auto board = std::make_shared<diamond>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}