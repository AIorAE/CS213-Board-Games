#include "Infinity_Tic-Tac-Toe.h"
#include <iostream>
#include <limits>

InfinityBoard::InfinityBoard() :bgf::Board<char>(3, 3, BLANK) {}

bool InfinityBoard::is_draw(const bgf::Player<char>& player) const {
    return false;  // Infinity Tic-Tac-Toe is never a draw.
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}  // Optional method for Random bots.

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    board[x][y] = sym;
    placed_moves.emplace_back(x, y);
    ++n_moves;
    if (placed_moves.size() > 6 && !has_line(sym)) {
        auto t = placed_moves.front();
        board[t.first][t.second] = BLANK;
        placed_moves.pop_front();
    }
    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();
    return has_line(sym);
}

bool InfinityBoard::has_line(char s) const {
    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
InfinityUI::setup_players() {

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    // Player 1
    std::string name = prompt_player_name("Player 1");
    bgf::PlayerType type = prompt_player_type("Player 1");

    while (type == bgf::PlayerType::AI) {
        display_message("Smart AI is not available in Infinity Tic-Tac-Toe.");
        type = prompt_player_type("Player 1");
    }

    if (type == bgf::PlayerType::RANDOM) {
        players[0] = std::make_shared<bgf::RandomPlayer<char>>(name, 'X');
    }
    else if (type == bgf::PlayerType::HUMAN) {
        players[0] = std::make_shared<bgf::Player<char>>(name, 'X', type);
    }

    // Player 2
    name = prompt_player_name("Player 2");
    type = prompt_player_type("Player 2");

    while (type == bgf::PlayerType::AI) {
        display_message("Smart AI is not available in Infinity Tic-Tac-Toe.");
        type = prompt_player_type("Player 2");
    }

    if (type == bgf::PlayerType::RANDOM) {
        players[1] = std::make_shared<bgf::RandomPlayer<char>>(name, 'O');
    }
    else if (type == bgf::PlayerType::HUMAN) {
        players[1] = std::make_shared<bgf::Player<char>>(name, 'O', type);
    }

    return players;
}


std::optional<bgf::Move<char>> InfinityUI::get_human_move(
    const bgf::Player<char>& player
) {
    int row, col;

    const bgf::Board<char>* board = player.get_board_ptr();

    while (true) {

        std::cout << "Enter row and column: ";

        if (!(std::cin >> row >> col)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "Invalid input. Enter numbers only.\n";
            continue;
        }


        if (!board->in_bounds(row, col)) {
            std::cout << "Invalid position. Try again.\n";
            continue;
        }

        if (board->get_cell(row, col) != ' ') {
            std::cout << "Cell is occupied. Try again.\n";
            continue;
        }

        break;
    }

    return bgf::Move<char>(row, col, player.get_symbol());
}