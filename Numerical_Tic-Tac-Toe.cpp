#include "Numerical_Tic-Tac-Toe.h"

// ==================== NumericalBoard ====================

NumericalBoard::NumericalBoard()
    : bgf::Board<int>(3, 3, BLANK) {
    used = std::vector<bool>(10, false);
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || sym < 1 || sym > 9 || ((!(sym % 2 == 0) && !(n_moves % 2 == 0)) || (sym % 2 == 0 && n_moves % 2 == 0))) {
        return false;
    }

    board[x][y] = sym;
    used[sym] = true;
    ++n_moves;
    return true;
}

/*bool NumericalBoard::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] == BLANK || sym < 1 || sym > 9 || ((!(sym % 2 == 0) && !(n_moves % 2 == 0)) || (sym % 2 == 0 && n_moves % 2 == 0))) {
        return false;
    }
    used[sym] = false;
    board[x][y] = BLANK;
    --n_moves;
    return true;
}*/ // Optional method for Smart AI

bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    int s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] > 0 && board[i][1] > 0 && board[i][2] > 0 && (board[i][0] + board[i][1] + board[i][2]) == 15) ||
            (board[0][i] > 0 && board[1][i] > 0 && board[2][i] > 0 && (board[0][i] + board[1][i] + board[2][i]) == 15)) {
            return true;
        }
    }

    return (board[0][0] > 0 && board[1][1] > 0 && board[2][2] > 0 && (board[0][0] + board[1][1] + board[2][2]) == 15) || 
        (board[0][2] > 0 && board[1][1] > 0 && board[2][0] > 0 && (board[0][2] + board[1][1] + board[2][0]) == 15);
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

/*std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return std::make_unique<NumericalBoard>(*this);
}*/ // Optional method for Smart AI

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;
    
    if (symbol == 1) {
        moves.reserve(((9  - n_moves) * (5 - (n_moves / 2))));

        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                if (board[i][j] == BLANK) {
                    if (!used[1]) moves.emplace_back(i, j, 1);
                    if (!used[3]) moves.emplace_back(i, j, 3);
                    if (!used[5]) moves.emplace_back(i, j, 5);
                    if (!used[7]) moves.emplace_back(i, j, 7);
                    if (!used[9]) moves.emplace_back(i, j, 9);
                }
            }
        }
        return moves;
    }
    moves.reserve(((9 - n_moves) * (4 - floor((n_moves / 2)))));

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                if (!used[2]) moves.emplace_back(i, j, 2);
                if (!used[4]) moves.emplace_back(i, j, 4);
                if (!used[6]) moves.emplace_back(i, j, 6);
                if (!used[8]) moves.emplace_back(i, j, 8);
            }
        }
    }
    return moves;
} // Optional method for Smart AI and  Random bots

// ==================== NumericalMinimaxPlayer ====================
// 
//                انطلق يا عبدالرحمن ربنا يوفقك
// 
// ==================== XOConsoleUI ===============================

NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3) {
}

void NumericalConsoleUI::display_board_matrix(const std::vector<std::vector<int>>& matrix) const {
    if (matrix.empty() || matrix[0].empty()) return;

    int rows = static_cast<int>(matrix.size());
    int cols = static_cast<int>(matrix[0].size());

    std::cout << "\n    ";
    for (int j = 0; j < cols; ++j)
        std::cout << std::setw(cell_width + 1) << j;
    std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";

    for (int i = 0; i < rows; ++i) {
        std::cout << std::setw(2) << i << " |";
        for (int j = 0; j < cols; ++j)
            if (matrix[i][j] != 0) {
                std::cout << std::setw(cell_width) << matrix[i][j] << " |";
            }
            else {
                std::cout << std::setw(cell_width) << ' ' << " |";
            }
        std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";
    }
    std::cout << std::endl;
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, int symbol) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
        /*case bgf::PlayerType::AI:
            return std::make_shared<NumericalMinimaxPlayer>(name, symbol);*/
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player Odd", 1),
        create_player("Player Even", 2)
    };
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int x, y, num;
    if (player.get_symbol() == 1) {
        std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
            << "), enter x, y (0 to 2) and the number {1, 3, 5, 7, 9}: ";
    }
    else {
        std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
            << "), enter x, y (0 to 2) and the number {2, 4, 6, 8}: ";
    }

    while (!(std::cin >> x >> y >> num) || x < 0 || x > 2 || y < 0 || y > 2 || num < 1 || num > 9) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter the two numbers x, y between 0 and 2 and the number between 1 and 9: ";
    }

    return bgf::Move<int>(x, y, num);
}