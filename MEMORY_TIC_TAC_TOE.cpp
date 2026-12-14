#include "Memory_Tic_Tac_Toe.h"
#include <cctype>
#include <iostream>
#include <limits>

namespace memory_game {

    MemoryBoard::MemoryBoard() : bgf::Board<char>(3, 3, '.') {}

    char MemoryBoard::get_mark_at(int r, int c) const {
        auto it = hidden_marks.find({ r, c });
        if (it == hidden_marks.end()) return blank_symbol;
        return it->second;
    }

    bool MemoryBoard::update_board(const bgf::Move<char>& move) {
        int x = move.get_x();
        int y = move.get_y();
        char mark = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

        if (!in_bounds(x, y)) return false;
        if (board[x][y] != blank_symbol) return false;
        if (mark != 'X' && mark != 'O') return false;

        board[x][y] = '*';
        hidden_marks[{x, y}] = mark;
        ++n_moves;
        return true;
    }

    bool MemoryBoard::is_win(const bgf::Player<char>& player) const {
        char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(player.get_symbol())));

        auto same_three = [&](char a, char b, char c) {
            return a == sym && b == sym && c == sym;
            };

        for (int i = 0; i < rows; ++i) {
            if (same_three(get_mark_at(i, 0), get_mark_at(i, 1), get_mark_at(i, 2))) {
                return true;
            }
        }

        for (int j = 0; j < columns; ++j) {
            if (same_three(get_mark_at(0, j), get_mark_at(1, j), get_mark_at(2, j))) {
                return true;
            }
        }

        if (same_three(get_mark_at(0, 0), get_mark_at(1, 1), get_mark_at(2, 2)) ||
            same_three(get_mark_at(0, 2), get_mark_at(1, 1), get_mark_at(2, 0))) {
            return true;
        }

        return false;
    }

    bool MemoryBoard::is_draw(const bgf::Player<char>& player) const {
        if (n_moves < rows * columns) return false;
        if (is_win(player)) return false;

        char opp_sym = (std::toupper(static_cast<unsigned char>(player.get_symbol())) == 'X') ? 'O' : 'X';
        bgf::Player<char> opp("Opponent", opp_sym, bgf::PlayerType::HUMAN);
        return !is_win(opp);
    }

    std::vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
        std::vector<bgf::Move<char>> moves;
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < columns; ++c) {
                if (board[r][c] == blank_symbol) {
                    moves.emplace_back(r, c, symbol);
                }
            }
        }
        return moves;
    }

    std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const {
        return std::vector<std::vector<char>>(rows, std::vector<char>(columns, blank_symbol));
    }

    std::unique_ptr<bgf::Board<char>> MemoryBoard::clone() const {
        return std::make_unique<MemoryBoard>(*this);
    }

    MemoryConsoleUI::MemoryConsoleUI() : bgf::ConsoleUI<char>(3) {
        display_message("Welcome to Memory Tic-Tac-Toe!");
    }

    std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI::setup_players() {
        std::string name1 = prompt_player_name("Player 1 (X)");
        bgf::PlayerType type1 = prompt_player_type("Player 1 (X)");

        std::string name2 = prompt_player_name("Player 2 (O)");
        bgf::PlayerType type2 = prompt_player_type("Player 2 (O)");

        auto make_player = [](const std::string& name, char sym, bgf::PlayerType type) -> std::shared_ptr<bgf::Player<char>> {
            if (type == bgf::PlayerType::RANDOM || type == bgf::PlayerType::AI) {
                return std::make_shared<bgf::RandomPlayer<char>>(name, sym);
            }
            return std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
            };

        return { make_player(name1, 'X', type1), make_player(name2, 'O', type2) };
    }

    std::optional<bgf::Move<char>> MemoryConsoleUI::get_human_move(const bgf::Player<char>& player) {
        int x = -1;
        int y = -1;

        std::cout << player.get_name() << " (" << player.get_symbol() << ") - enter row and column (0-2): ";
        if (!(std::cin >> x >> y)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }

        if (x < 0 || x >= 3 || y < 0 || y >= 3) {
            return std::nullopt;
        }

        return bgf::Move<char>(x, y, player.get_symbol());
    }

}