#pragma once
#ifndef SUS_GAME_H
#define SUS_GAME_H

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace sus_game {

    class SUSBoard : public bgf::Board<char> {
    private:
        char blank_symbol = '.';
        std::array<int, 2> scores{ 0, 0 };
        std::array<char, 2> player_symbols{ 'S', 'U' };

        int count_sus_sequences() const;
        int player_index_for_symbol(char symbol) const;

    public:
        SUSBoard();

        bool update_board(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;

        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
        std::unique_ptr<bgf::Board<char>> clone() const override;

        int get_score(int player_idx) const;
        int get_score_by_symbol(char symbol) const;
    };

    class SUSConsoleUI : public bgf::ConsoleUI<char> {
    public:
        SUSConsoleUI();

        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    };

}

#endif