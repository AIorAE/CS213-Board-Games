#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Numerical_Tic-Tac-Toe.h"
#include "Infinity_Tic-Tac-Toe.h"
#include "Memory_Tic_Tac_Toe.h"
#include "sus.h"
#include "Four_in_a_row.h"
#include "5x5_Tic-Tac-Toe.h"
#include "Word_Tic-tac-toe.h"
#include "Misere_Tic-Tac-Toe.h"
#include "Diamond_Tic-Tac-Toe.h"
#include "4x4 Tic-Tac-Toe.h"
#include "Pyramid Tic-Tac-Toe.h"
#include <iostream>

void play_SUS() {
    auto ui = std::make_shared<sus_game::SUSConsoleUI>();
    auto board = std::make_shared<sus_game::SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_Four_in_a_row() {
    auto ui = std::make_shared<c4_game::ConnectFourConsoleUI>();
    auto board = std::make_shared<c4_game::ConnectFourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_5x5() {
    auto ui = std::make_shared<FivexFiveConsoleUI>();
    auto board = std::make_shared<FivexFiveBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_Word() {
    auto ui = std::make_shared<WordConsoleUI>();
    auto board = std::make_shared<WordBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_misere() {
    auto board = std::make_shared<MisereBoard>();
    auto ui = std::make_shared<MisereConsoleUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
void play_diamond() {
    auto board = std::make_shared<DiamondBoard>();
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
void play_4x4() {
    auto ui = std::make_shared<fourxfourConsoleUI>();
    auto board = std::make_shared<fourxfourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_Pyramid() {
    auto board = std::make_shared<pyramidBoard>();
    auto ui = std::make_shared<pyramidConsoleUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_Numerical() {
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}
void play_Infinity() {
    auto ui = std::make_shared<InfinityUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_Memory() {
    auto board = std::make_shared<memory_game::MemoryBoard>();
    auto ui = std::make_shared<memory_game::MemoryConsoleUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. SUS\n"
            << "2. Four-in-a-row\n"
            << "3. 5x5 Tic-Tac-Toe\n"
            << "4. Word Tic-Tac-Toe\n"
            << "5. Misere Tic-Tac-Toe\n"
            << "6. Diamond Tic-Tac-Toe\n"
            << "7. 4x4 Tic-Tac-Toe\n"
            << "8. Pyramid Tic-Tac-Toe\n"
            << "9. Classic X-O (3x3)\n"
            << "10. Numerical Tic-Tac-Toe\n"
            << "11. Infinity Tic-Tac-Toe\n"
            << "12. Memory_Tic_Tac_Toe\n"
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
            play_SUS();
            break;
        case 2:
            play_Four_in_a_row();
            break;
        case 3:
            play_5x5();
            break;
        case 4:
            play_Word();
            break;
        case 5:
            play_misere();
            break;
        case 6:
            play_diamond();
            break;
        case 7:
            play_4x4();
            break;
        case 8:
            play_Pyramid();
            break;
        case 9:
            play_xo();
            break;
        case 10:
            play_Numerical();
            break;
        case 11:
            play_Infinity();
            break;
        case 12:
            play_Memory();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}