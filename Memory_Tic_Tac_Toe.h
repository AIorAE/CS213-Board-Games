#pragma once
#ifndef MEMORY_TIC_TAC_TOE_H
#define MEMORY_TIC_TAC_TOE_H

#include "BoardGame_Framework.h"
#include <array>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace memory_game {

    class MemoryBoard : public bgf::Board<char> {
    private:
        char blank_symbol = '.';
        std::map<std::pair<int, int>, char> hidden_marks;

        char get_mark_at(int r, int c) const;

    public:
        MemoryBoard();

        bool update_board(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;

        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
        std::vector<std::vector<char>> get_display_matrix() const override;
        std::unique_ptr<bgf::Board<char>> clone() const override;
    };

    class MemoryConsoleUI : public bgf::ConsoleUI<char> {
    public:
        MemoryConsoleUI();

        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    };

} // namespace memory_game

#endif