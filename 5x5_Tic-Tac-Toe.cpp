#include "5x5_Tic-Tac-Toe.h"

// ===================== FivexFiveBoard ====================

FivexFiveBoard::FivexFiveBoard()
    : bgf::Board<char>(5, 5, BLANK) {
}

bool FivexFiveBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool FivexFiveBoard::is_win(const bgf::Player<char>& player) const {
    char s = 'X';
    char t = 'O';
    int countX = 0, countO = 0;

    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            if (j < 3) {
                if (board[i][j] == s && board[i][j + 1] == s && board[i][j + 2] == s) countX++;
                if (board[i][j] == t && board[i][j + 1] == t && board[i][j + 2] == t) countO++;
            }
            if (i < 3) {
                if (board[i][j] == s && board[i + 1][j] == s && board[i + 2][j] == s) countX++;
                if (board[i][j] == t && board[i + 1][j] == t && board[i + 2][j] == t) countO++;
            }
            if (i < 3 && j < 3) {
                if (board[i][j] == s && board[i + 1][j + 1] == s && board[i + 2][j + 1] == s) countX++;
                if (board[i][j] == t && board[i + 1][j + 1] == t && board[i + 2][j + 1] == t) countO++;
            }
        }
        for (int j = 4; j > 1; --j) {
            if (i < 3) {
                if (board[i][j] == s && board[i + 1][j - 1] == s && board[i + 2][j - 1] == s) countX++;
                if (board[i][j] == t && board[i + 1][j - 1] == t && board[i + 2][j - 1] == t) countO++;
            }
        }
    }
    if (n_moves == 24 && countX < countO) return true;
    return false;
}

bool FivexFiveBoard::is_lose(const bgf::Player<char>& player) const {
    char s = 'X';
    char t = 'O';
    int countX = 0, countO = 0;

    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            if (j < 3) {
                if (board[i][j] == s && board[i][j + 1] == s && board[i][j + 2] == s) countX++;
                if (board[i][j] == t && board[i][j + 1] == t && board[i][j + 2] == t) countO++;
            }
            if (i < 3) {
                if (board[i][j] == s && board[i + 1][j] == s && board[i + 2][j] == s) countX++;
                if (board[i][j] == t && board[i + 1][j] == t && board[i + 2][j] == t) countO++;
            }
            if (i < 3 && j < 3) {
                if (board[i][j] == s && board[i + 1][j + 1] == s && board[i + 2][j + 1] == s) countX++;
                if (board[i][j] == t && board[i + 1][j + 1] == t && board[i + 2][j + 1] == t) countO++;
            }
        }
        for (int j = 4; j > 1; --j) {
            if (i < 3) {
                if (board[i][j] == s && board[i + 1][j - 1] == s && board[i + 2][j - 1] == s) countX++;
                if (board[i][j] == t && board[i + 1][j - 1] == t && board[i + 2][j - 1] == t) countO++;
            }
        }
    }
    if (n_moves == 24 && countX > countO) return true;
    return false;
}

bool FivexFiveBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 24 && !is_win(player);
}

std::vector<bgf::Move<char>> FivexFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== XOConsoleUI ====================

FivexFiveConsoleUI::FivexFiveConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FivexFiveConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            display_message("Smart AI is not available.");
            prompt_player_type(label);
            break;
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> FivexFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

