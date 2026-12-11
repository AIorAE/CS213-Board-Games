#include "4x4 Tic-Tac-Toe.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <cmath>

 fourxfourBoard::fourxfourBoard() :bgf::Board<char>(4, 4, BLANK) {
    for(int i = 0; i < 4; i++){
        if(i % 2 == 0){
            board[3][i] = 'X';
            board[0][i] = 'O';
        }
        else{
            board[0][i] = 'X';
            board[3][i] = 'O';
        }
    }
 }

 bool fourxfourBoard:: update_board(const bgf::Move<char>& move){
   if(!move.has_origin()) return false;

   int a = move.get_x();
   int b = move.get_y();
   int x = move.get_from_x().value();
   int y = move.get_from_y().value();
   char sym = move.get_symbol();
   if(!in_bounds(a,b) || !in_bounds(x,y)){
    return false;
   }
   if(board[x][y] != sym || board[a][b] !=BLANK){
     return false;
   } 
   if(abs((a-x)) + abs((b-y)) > 1 ){
     return false;
   }
   board[x][y] = BLANK;
   board[a][b] = sym;
   return true;
 }

   bool fourxfourBoard :: is_win(const bgf::Player<char>& player) const{
    char s = player.get_symbol();
        for (int i = 0; i < 4; ++i) {
            if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
                (board[i][1] == s && board[i][2] == s && board[i][3] == s) ||
                (board[0][i] == s && board[1][i] == s && board[2][i] == s) ||
                (board[1][i] == s && board[2][i] == s && board[3][i] == s)) {
                 return true;
            }
        }
    for (int i = 0; i < 2; ++i) {
      for (int j = 0; j < 2; ++j) {
         if (board[i][j] == s &&
            board[i + 1][j + 1] == s &&
            board[i + 2][j + 2] == s) {
            return true;
         }
      }
    }
    for (int i = 0; i < 2; ++i) {
      for (int j = 2; j < 4; ++j) {
          if (board[i][j] == s &&
              board[i + 1][j - 1] == s &&
              board[i + 2][j - 2] == s) {
              return true;
           }
       }
   }
   return false;
}

bool fourxfourBoard :: is_draw(const bgf::Player<char>& player) const {
    return false; // 4x4 Tic-Tac-Toe is never a draw.
}

std::vector<bgf::Move<char>> fourxfourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for(int i = 0; i < 4; i++){
        for(int j =0; j < 4; j++){
            if(board[i][j] == symbol){
                if(in_bounds(i-1 , j) && board[i-1][j]==BLANK){
                    moves.emplace_back(i-1, j, symbol, i, j);
                }
                if(in_bounds(i+1 , j) && board[i+1][j]==BLANK){
                    moves.emplace_back(i+1, j, symbol, i, j);
                }
                if(in_bounds(i , j-1) && board[i][j-1]==BLANK){
                    moves.emplace_back(i, j-1, symbol, i, j);
                }
                if(in_bounds(i , j+1) && board[i][j+1]==BLANK){
                    moves.emplace_back(i, j+1, symbol, i, j);
                }
            }
        }
    }
    return moves;
}

std::unique_ptr<bgf::Board<char>> fourxfourBoard::clone() const {
    return std::make_unique<fourxfourBoard>(*this);
}

bool fourxfourBoard::undo_move(const bgf::Move<char>& move) {
  if(!move.has_origin()) return false;

   int a = move.get_x();
   int b = move.get_y();
   int x = move.get_from_x().value();
   int y = move.get_from_y().value();
   char sym = move.get_symbol();
   if(!in_bounds(a,b) || !in_bounds(x,y)){
    return false;
   }
   if(board[a][b] != sym || board[x][y] !=BLANK){
     return false;
   } 
   if(abs((a-x)) + abs((b-y)) > 1 ){
     return false;
   }
   board[x][y] = sym;
   board[a][b] = BLANK;
   return true;
 }

//  fourxfourMinimaxPlayer   

fourxfourMinimaxPlayer::fourxfourMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

char fourxfourMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int fourxfourMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 10 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10;
    if (sim_board.is_draw(self_probe) || depth >= 4) return 0;

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    } else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> fourxfourMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    auto sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    auto candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    bgf::Move<char> best_move = candidates[0];

    for (const auto& move : candidates) {
        if (!sim_board->update_board(move)) continue;
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

fourxfourConsoleUI::fourxfourConsoleUI()
    : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> fourxfourConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<fourxfourMinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> fourxfourConsoleUI::get_human_move(const bgf::Player<char>& player) {
   int x, y, a, b;
   std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
   << ") - Enter from_x, from_y, to_x, to_y (0 to 3): ";
   while (!(std::cin >> x >> y >> a >> b) || x<0 || x>3 || y<0 || y>3 || a<0 || a>3 || b<0 || b>3){
    std::cin.clear();   
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Invalid input. Please enter four numbers between 0 and 3: ";
   }
   return bgf::Move<char>(a, b, player.get_symbol(), x, y);
}