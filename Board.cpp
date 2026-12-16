#include "Board.h"
#include "Rook.h"
#include "Queen.h"
#include "Bishop.h"
#include "Knight.h"
#include "King.h"
#include "Pawn.h"

Board:: Board(){
  //White pieces
grid[0][0] = std::make_unique<Rook>('W',0,0);
grid[0][7] = std::make_unique<Rook>('W',0,7);
grid[0][1] = std::make_unique<Knight>('W', 0, 1);
grid[0][6] = std::make_unique<Knight>('W', 0, 6);
grid[0][2] = std::make_unique<Bishop>('W', 0, 2);
grid[0][5] = std::make_unique<Bishop>('W', 0, 5);
grid[0][3] = std::make_unique<Queen>('W', 0, 3);
grid[0][4] = std::make_unique<King>('W', 0, 4);
//Black pieces
grid[7][7] = std::make_unique<Rook>('B',7,7);
grid[7][0] = std::make_unique<Rook>('B',7,0);
grid[7][1] = std::make_unique<Knight>('B', 7, 1);
grid[7][6] = std::make_unique<Knight>('B', 7, 6);
grid[7][2] = std::make_unique<Bishop>('B', 7, 2);
grid[7][5] = std::make_unique<Bishop>('B', 7, 5);
grid[7][3] = std::make_unique<Queen>('B', 7, 3);
grid[7][4] = std::make_unique<King>('B', 7, 4);

//Pawns
char c = 'W';
for (int i=1; i<7; i+=5){
  for (int j=0;j<8;j++){
    grid[i][j] = std::make_unique<Pawn>(c,i,j);
  }
  c = 'B';
}

}
bool Board:: inBounds (int row, int col) const{
  if (row>7 || row<0 || col>7 ||col<0){
    return false;
  }
  return true;
}

bool Board:: isEmpty(int row, int col) const{
   return grid[row][col] == nullptr;
}

Piece* Board:: getPieceAt(int row, int col) const{
  Piece * current = grid[row][col].get();
  return current;
}

void Board::makeMove(Move& move){
    // 1. whatever is on the destination gets captured (null if empty)
    move.captured = std::move(grid[move.to.row][move.to.col]);

    // 2. move the piece from -> to
    grid[move.to.row][move.to.col] = std::move(grid[move.from.row][move.from.col]);

    // 3. keep the piece's own row/col in sync
    grid[move.to.row][move.to.col]->setPosition(move.to.row, move.to.col);
}