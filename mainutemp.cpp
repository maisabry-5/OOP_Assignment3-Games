#include <iostream>
#include <memory>
#include <limits>
#include "BoardGame_Framework.h"
#include "first_game.h"
#include "second game.h.cpp"

using namespace std;
using namespace bgf;

template <typename T, typename BoardType, typename UIType>
void run_game() {
    auto board = make_shared<BoardType>();
    auto ui = make_shared<UIType>();
    auto players = ui->setup_players();

    GameEngine<T> engine(board, players, ui);
    engine.run();
}

int main() {
    while (true) {
        cout << "\n===== Board Games Menu =====\n";
        cout << "1. SUS Game\n";
        cout << "2. Numerical Game\n";
        cout << "0. Exit\n";
        cout << "Choose an option: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        if (choice == 0) {
            break;
        }

        switch (choice) {
            case 1:
                run_game<char, SUSBoard, SUSConsoleUI>();
                break;
            case 2:
                run_game<int, NumericalBoard, NumericalConsoleUI>();
                break;
            default:
                cout << "Invalid choice. Try again.\n";
                break;
        }
    }

    return 0;
}
