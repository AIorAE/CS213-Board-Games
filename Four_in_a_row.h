#ifndef FOUR_IN_A_ROW_H
#define FOUR_IN_A_ROW_H

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace c4_game {

    class ConnectFourBoard : public bgf::Board<char> {
    private:
        static constexpr int ROWS = 6;
        static constexpr int COLS = 7;
        static constexpr char EMPTY = ' ';

        int lowest_empty_row(int col) const;
        bool check_four_at(int r, int c, char sym) const;

    public:
        ConnectFourBoard();

        bool update_board(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_lose(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;

        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
        std::unique_ptr<bgf::Board<char>> clone() const override;
    };

    class ConnectFourConsoleUI : public bgf::ConsoleUI<char> {
    public:
        ConnectFourConsoleUI();
        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    };

    class ConnectFourSmartAI : public bgf::Player<char> {
    private:
        int score_window(char a, char b, char c, char d, char me, char opp) const;
        int evaluate_grid(const std::vector<std::vector<char>>& grid, char me) const;

    public:
        ConnectFourSmartAI(std::string name, char symbol);
        std::optional<bgf::Move<char>> choose_move() override;
    };

}
#endif