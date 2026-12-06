//
// Created by hp on 06/12/2026.
//

#ifndef CS213_BOARD_GAMES_INFINITY_TIC_TAC_TOE_UI_H
#define CS213_BOARD_GAMES_INFINITY_TIC_TAC_TOE_UI_H

#include "BoardGame_Framework.h"

class InfinityConsoleUI : public bgf::ConsoleUI<char> {
public:
    InfinityConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override;

    std::optional<bgf::Move<char>>
        get_human_move(const bgf::Player<char>& player) override;
};
#endif //CS213_BOARD_GAMES_INFINITY_TIC_TAC_TOE_UI_H
