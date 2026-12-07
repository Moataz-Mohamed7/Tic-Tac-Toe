#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "SUS_Game.h"
#include <iostream>

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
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

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Classic X-O (3x3)\n"
            << "2. SUS (3x3)\n"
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
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}