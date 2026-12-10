#include "sus.h"
#include <iostream>
#include <limits>

namespace sus_game {

    namespace {
        int check_sus_line(char c1, char c2, char c3) {
            return (c1 == 'S' && c2 == 'U' && c3 == 'S') ? 1 : 0;
        }
    }

    SUSBoard::SUSBoard() : bgf::Board<char>(3, 3, '.') {
        scores = { 0, 0 };
        player_symbols = { 'S', 'U' };
    }

    int SUSBoard::player_index_for_symbol(char symbol) const {
        if (symbol == player_symbols[0]) return 0;
        if (symbol == player_symbols[1]) return 1;
        return -1;
    }

    int SUSBoard::count_sus_sequences() const {
        int total = 0;


        for (int r = 0; r < rows; ++r) {
            total += check_sus_line(board[r][0], board[r][1], board[r][2]);
        }


        for (int c = 0; c < columns; ++c) {
            total += check_sus_line(board[0][c], board[1][c], board[2][c]);
        }


        total += check_sus_line(board[0][0], board[1][1], board[2][2]);
        total += check_sus_line(board[0][2], board[1][1], board[2][0]);

        return total;
    }

    bool SUSBoard::update_board(const bgf::Move<char>& move) {
        int x = move.get_x();
        int y = move.get_y();
        char mark = move.get_symbol();

        if (!in_bounds(x, y)) return false;
        if (board[x][y] != blank_symbol) return false;

        int idx = player_index_for_symbol(mark);
        if (idx == -1) return false;

        int before_count = count_sus_sequences();
        board[x][y] = mark;
        ++n_moves;
        int after_count = count_sus_sequences();

        int gained = after_count - before_count;
        if (gained > 0) {
            scores[idx] += gained;
        }

        return true;
    }

    bool SUSBoard::is_win(const bgf::Player<char>& player) const {
        if (n_moves < rows* columns) return false;

        int idx = player_index_for_symbol(player.get_symbol());
        if (idx == -1) return false;

        int other_idx = 1 - idx;
        return scores[idx] > scores[other_idx];
    }

    bool SUSBoard::is_draw(const bgf::Player<char>&) const {
        if (n_moves < rows * columns) return false;
        return scores[0] == scores[1];
    }

    std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
        std::vector<bgf::Move<char>> moves;
        if (player_index_for_symbol(symbol) == -1) return moves;

        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < columns; ++c) {
                if (board[r][c] == blank_symbol) {
                    moves.emplace_back(r, c, symbol);
                }
            }
        }
        return moves;
    }

    std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
        auto copy = std::make_unique<SUSBoard>();
        copy->board = this->board;
        copy->n_moves = this->n_moves;
        copy->scores = this->scores;
        copy->player_symbols = this->player_symbols;
        return copy;
    }

    int SUSBoard::get_score(int player_idx) const {
        if (player_idx < 0 || player_idx > 1) return 0;
        return scores[player_idx];
    }

    int SUSBoard::get_score_by_symbol(char symbol) const {
        int idx = player_index_for_symbol(symbol);
        return (idx == -1) ? 0 : scores[idx];
    }

    SUSConsoleUI::SUSConsoleUI() : bgf::ConsoleUI<char>(3) {}

    std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
        std::string name1 = prompt_player_name("Player 1 (S)");
        bgf::PlayerType type1 = prompt_player_type("Player 1 (S)");

        std::string name2 = prompt_player_name("Player 2 (U)");
        bgf::PlayerType type2 = prompt_player_type("Player 2 (U)");

        auto make_p = [](const std::string& name, char sym, bgf::PlayerType type) -> std::shared_ptr<bgf::Player<char>> {
            if (type == bgf::PlayerType::RANDOM) {
                return std::make_shared<bgf::RandomPlayer<char>>(name, sym);
            }
            return std::make_shared<bgf::Player<char>>(name, sym, type);
            };

        return { make_p(name1, 'S', type1), make_p(name2, 'U', type2) };
    }

    std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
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