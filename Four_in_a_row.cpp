#include "Four_in_a_row.h"
#include <algorithm>
#include <iostream>
#include <limits>

namespace c4_game {

    ConnectFourBoard::ConnectFourBoard() : bgf::Board<char>(ROWS, COLS, EMPTY) {}

    int ConnectFourBoard::lowest_empty_row(int col) const {
        if (col < 0 || col >= columns) return -1;
        for (int r = rows - 1; r >= 0; --r) {
            if (board[r][col] == EMPTY) return r;
        }
        return -1;
    }

    bool ConnectFourBoard::check_four_at(int r, int c, char sym) const {
        const int dr[4] = { 0, 1, 1, 1 };
        const int dc[4] = { 1, 0, 1, -1 };

        for (int dir = 0; dir < 4; ++dir) {
            int count = 0;
            for (int step = 0; step < 4; ++step) {
                int nr = r + dr[dir] * step;
                int nc = c + dc[dir] * step;
                if (in_bounds(nr, nc) && board[nr][nc] == sym) {
                    ++count;
                }
                else {
                    break;
                }
            }
            if (count == 4) return true;
        }
        return false;
    }

    bool ConnectFourBoard::update_board(const bgf::Move<char>& move) {
        int col = move.get_y();
        int row = lowest_empty_row(col);
        if (row == -1) return false;

        board[row][col] = move.get_symbol();
        ++n_moves;
        return true;
    }

    bool ConnectFourBoard::is_win(const bgf::Player<char>& player) const {
        char sym = player.get_symbol();
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < columns; ++c) {
                if (board[r][c] == sym && check_four_at(r, c, sym)) {
                    return true;
                }
            }
        }
        return false;
    }

    bool ConnectFourBoard::is_lose(const bgf::Player<char>& player) const {
        char opp_sym = (player.get_symbol() == 'X') ? 'O' : 'X';
        bgf::Player<char> opp("Opponent", opp_sym, bgf::PlayerType::HUMAN);
        return is_win(opp);
    }

    bool ConnectFourBoard::is_draw(const bgf::Player<char>& player) const {
        if (is_win(player) || is_lose(player)) return false;
        return n_moves >= rows * columns;
    }

    std::vector<bgf::Move<char>> ConnectFourBoard::get_valid_moves(char symbol) const {
        std::vector<bgf::Move<char>> moves;
        for (int c = 0; c < columns; ++c) {
            int r = lowest_empty_row(c);
            if (r != -1) {
                moves.emplace_back(r, c, symbol);
            }
        }
        return moves;
    }

    std::unique_ptr<bgf::Board<char>> ConnectFourBoard::clone() const {
        return std::make_unique<ConnectFourBoard>(*this);
    }

    ConnectFourConsoleUI::ConnectFourConsoleUI() : bgf::ConsoleUI<char>(3) {}

    std::array<std::shared_ptr<bgf::Player<char>>, 2> ConnectFourConsoleUI::setup_players() {
        std::string p1_name = prompt_player_name("Player 1 (X)");
        bgf::PlayerType p1_type = prompt_player_type("Player 1 (X)");

        std::string p2_name = prompt_player_name("Player 2 (O)");
        bgf::PlayerType p2_type = prompt_player_type("Player 2 (O)");

        auto make_p = [](const std::string& name, char sym, bgf::PlayerType type) -> std::shared_ptr<bgf::Player<char>> {
            if (type == bgf::PlayerType::RANDOM) {
                return std::make_shared<bgf::RandomPlayer<char>>(name, sym);
            }
            if (type == bgf::PlayerType::AI) {
                return std::make_shared<ConnectFourSmartAI>(name, sym);
            }
            return std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
            };

        return { make_p(p1_name, 'X', p1_type), make_p(p2_name, 'O', p2_type) };
    }

    std::optional<bgf::Move<char>> ConnectFourConsoleUI::get_human_move(const bgf::Player<char>& player) {
        int col = -1;
        std::cout << player.get_name() << " (" << player.get_symbol() << "), enter column (0-6): ";
        if (!(std::cin >> col)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }
        return bgf::Move<char>(0, col, player.get_symbol());
    }

    ConnectFourSmartAI::ConnectFourSmartAI(std::string name, char symbol)
        : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

    int ConnectFourSmartAI::score_window(char a, char b, char c, char d, char me, char opp) const {
        int my_cnt = (a == me) + (b == me) + (c == me) + (d == me);
        int opp_cnt = (a == opp) + (b == opp) + (c == opp) + (d == opp);
        int empty_cnt = (a == ' ') + (b == ' ') + (c == ' ') + (d == ' ');

        if (my_cnt == 4) return 10000;
        if (opp_cnt == 4) return -10000;
        if (my_cnt == 3 && empty_cnt == 1) return 50;
        if (my_cnt == 2 && empty_cnt == 2) return 10;
        if (opp_cnt == 3 && empty_cnt == 1) return -80;
        return 0;
    }

    int ConnectFourSmartAI::evaluate_grid(const std::vector<std::vector<char>>& grid, char me) const {
        const int R = 6, C = 7;
        char opp = (me == 'X') ? 'O' : 'X';
        int score = 0;

        for (int r = 0; r < R; ++r) {
            if (grid[r][C / 2] == me) score += 6;
        }

        for (int r = 0; r < R; ++r) {
            for (int c = 0; c <= C - 4; ++c) {
                score += score_window(grid[r][c], grid[r][c + 1], grid[r][c + 2], grid[r][c + 3], me, opp);
            }
        }

        for (int c = 0; c < C; ++c) {
            for (int r = 0; r <= R - 4; ++r) {
                score += score_window(grid[r][c], grid[r + 1][c], grid[r + 2][c], grid[r + 3][c], me, opp);
            }
        }

        for (int r = 0; r <= R - 4; ++r) {
            for (int c = 0; c <= C - 4; ++c) {
                score += score_window(grid[r][c], grid[r + 1][c + 1], grid[r + 2][c + 2], grid[r + 3][c + 3], me, opp);
            }
        }
        for (int r = 3; r < R; ++r) {
            for (int c = 0; c <= C - 4; ++c) {
                score += score_window(grid[r][c], grid[r - 1][c + 1], grid[r - 2][c + 2], grid[r - 3][c + 3], me, opp);
            }
        }

        return score;
    }

    std::optional<bgf::Move<char>> ConnectFourSmartAI::choose_move() {
        const auto* b = get_board_ptr();
        char sym = get_symbol();
        if (!b) return std::nullopt;

        auto valid = b->get_valid_moves(sym);
        if (valid.empty()) return std::nullopt;

        bgf::Move<char> best_move = valid.front();
        int best_score = -100000000;

        for (const auto& m : valid) {
            auto copy_board = b->clone();
            if (!copy_board || !copy_board->update_board(m)) continue;
            int s = evaluate_grid(copy_board->get_board_matrix(), sym);
            if (s > best_score) {
                best_score = s;
                best_move = m;
            }
        }
        return best_move;
    }

}