//
// Created by hp on 14/12/2026.
//
#include "Diamond_Tic-Tac-Toe.h"
#include <cmath>
#include <iostream>
#include <limits>


// Fills the whole 5x5 grid with '#', then opens the 13 diamond cells.
DiamondBoard::DiamondBoard()
    : bgf::Board<char>(5, 5, VOID_CELL) {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (is_diamond_cell(r, c)) {
                board[r][c] = BLANK;
            }
        }
    }
}

bool DiamondBoard::is_diamond_cell(int r, int c) const {
    return in_bounds(r, c) && (std::abs(r - 2) + std::abs(c - 2) <= 2);
}

bool DiamondBoard::has_line_in_direction(char sym, int length, int dr, int dc) const {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (!is_diamond_cell(r, c) || board[r][c] != sym) continue;

            int count = 0;
            for (int step = 0; step < length; ++step) {
                int nr = r + step * dr;
                int nc = c + step * dc;
                if (is_diamond_cell(nr, nc) && board[nr][nc] == sym) {
                    ++count;
                } else {
                    break;
                }
            }
            if (count == length) return true;
        }
    }
    return false;
}

// Places a move on an empty diamond cell; false otherwise.
bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!is_diamond_cell(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

// Win = a line of 3 in one direction AND a line of 4 in a different direction.
bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();

    constexpr int dirs[4][2] = {
        {0, 1},   // Horizontal
        {1, 0},   // Vertical
        {1, 1},   // Main diagonal (\)
        {1, -1}   // Anti-diagonal (/)
    };

    bool has3[4] = { false, false, false, false };
    bool has4[4] = { false, false, false, false };

    for (int d = 0; d < 4; ++d) {
        has3[d] = has_line_in_direction(sym, 3, dirs[d][0], dirs[d][1]);
        has4[d] = has_line_in_direction(sym, 4, dirs[d][0], dirs[d][1]);
    }

    for (int d1 = 0; d1 < 4; ++d1) {
        if (!has3[d1]) continue;
        for (int d2 = 0; d2 < 4; ++d2) {
            if (d1 != d2 && has4[d2]) {
                return true;
            }
        }
    }

    return false;
}

//Draw when all 13 cells are filled and nobody won.
bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == TOTAL_PLAYABLE && !is_win(player);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (is_diamond_cell(r, c) && board[r][c] == BLANK) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}



DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}
// Smart AI is not available for this game, so that option is rejected.
std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        while (type == bgf::PlayerType::AI) {
            display_message("Smart AI is not available for Diamond Tic-Tac-Toe. Please choose Human or Random Computer.");
            type = prompt_player_type(label);
        }

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter x and y (0 to 4, '.' cells only): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}