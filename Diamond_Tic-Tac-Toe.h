//
// Created by hp on 14/12/2026.
//

#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

class DiamondBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = '.';
    static constexpr char VOID_CELL = '#';
    static constexpr int TOTAL_PLAYABLE = 13;

    bool is_diamond_cell(int r, int c) const;
    bool has_line_in_direction(char sym, int length, int dr, int dc) const;

public:
    DiamondBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class DiamondConsoleUI : public bgf::ConsoleUI<char> {
public:
    DiamondConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
