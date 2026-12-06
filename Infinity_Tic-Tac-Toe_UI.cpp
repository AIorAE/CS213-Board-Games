//
// Created by hp on 06/12/2026.
//
#include "Infinity_Tic-Tac-Toe_UI.h"
#include <iostream>
#include <limits>

InfinityConsoleUI::InfinityConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
InfinityConsoleUI::setup_players() {

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = {'X', 'O'};

    for (int i = 0; i < 2; i++) {
        std::string name = prompt_player_name(
            i == 0 ? "Player 1 (X)" : "Player 2 (O)"
        );

        int choice;

        std::cout << "Choose player type:\n";
        std::cout << "1. Human\n";
        std::cout << "2. Random Computer\n";

        while (!(std::cin >> choice) || choice < 1 || choice > 2) {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            std::cout << "Invalid choice. Enter 1 or 2: ";
        }

        if (choice == 1) {
            players[i] = std::make_shared<bgf::Player<char>>(
                name, symbols[i], bgf::PlayerType::HUMAN
            );
        } else {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(
                name, symbols[i]
            );
        }
    }

    return players;
}

std::optional<bgf::Move<char>>
InfinityConsoleUI::get_human_move(const bgf::Player<char>& player) {

    int row, col;
    const bgf::Board<char>* board = player.get_board_ptr();

    while (true) {
        std::cout << player.get_name()
                  << " (" << player.get_symbol()
                  << "), enter row and column: ";

        if (!(std::cin >> row >> col)) {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            std::cout << "Invalid input. Enter two numbers.\n";
            continue;
        }

        if (!board || !board->in_bounds(row, col)) {
            std::cout << "Invalid position. Try again.\n";
            continue;
        }

        if (board->get_cell(row, col) != ' ') {
            std::cout << "Cell is occupied. Try again.\n";
            continue;
        }

        return bgf::Move<char>(row, col, player.get_symbol());
    }
}