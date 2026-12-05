#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "numerical_tic_tac_toe.h"
#include "Game3_4.h"
#include <iostream>

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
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
    auto ui = std::make_shared<Word_TicTacToe_ConsoleUI>();
    auto board = std::make_shared<Word_TicTacToe_board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Classic X-O (3x3)\n"
            << "2. Numerical Tic-Tac-Toe (3x3)\n"
            << "3. Five-Five Tactoe (5x5)\n"
            << "4. Word Tic-Tac-Toe (3x3)\n"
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
            play_numerical_tic_tac_toe();
            break;
        case 3:
            play_five_five_tactoe();
            break;
        case 4:
            play_Word_Tactoe();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}