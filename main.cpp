#include "BoardGame_Framework.h"
#include "5x5 tic-tac.h"
#include <iostream>
#include <limits>
#include <memory>

void play_xo() {
    if (!WordDictionary::load("dic.txt")) {
        std::cout << "\nCould not open dic.txt. Put it in the project folder "
                     "(next to the .cpp files) and try again.\n";
        return;
    }

    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    ui->attach_board(board);
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
                  << "   FCAI Board Games Menu\n"
                  << "==============================\n"
                  << "1. 5x5 Word Tic-Tac-Toe\n"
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
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }

    std::cout << "Goodbye!\n";
    return 0;
}
