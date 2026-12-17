#include "Board.h"
#include "Rook.h"
#include "Queen.h"
#include "Bishop.h"
#include "Knight.h"
#include "King.h"
#include "Pawn.h"

Board:: Board(){
  //White pieces
grid[0][0] = new Rook('W',0,0);
grid[0][7] = new Rook('W',0,7);
grid[0][1] = new Knight('W', 0, 1);
grid[0][6] = new Knight('W', 0, 6);
grid[0][2] = new Bishop('W', 0, 2);
grid[0][5] = new Bishop('W', 0, 5);
grid[0][3] = new Queen('W', 0, 3);
grid[0][4] = new King('W', 0, 4);
//Black pieces
grid[7][7] = new Rook('B',7,7);
grid[7][0] = new Rook('B',7,0);
grid[7][1] = new Knight('B', 7, 1);
grid[7][6] = new Knight('B', 7, 6);
grid[7][2] = new Bishop('B', 7, 2);
grid[7][5] = new Bishop('B', 7, 5);
grid[7][3] = new Queen('B', 7, 3);
grid[7][4] = new King('B', 7, 4);

//Pawns
char c = 'W';
for (int i=1; i<7; i+=5){
  for (int j=0;j<8;j++){
    grid[i][j] = new Pawn(c,i,j);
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
  Piece * current = grid[row][col];
  return current;
}

void Board::makeMove(Move& move){
    // 1. whatever is on the destination gets captured (null if empty)
    move.captured = grid[move.to.row][move.to.col];
    grid[move.to.row][move.to.col] = nullptr;

    // 2. move the piece from -> to
    grid[move.to.row][move.to.col] = grid[move.from.row][move.from.col];
    grid[move.from.row][move.from.col] = nullptr;

    // 3. keep the piece's own row/col in sync
    grid[move.to.row][move.to.col]->setPosition(move.to.row, move.to.col);
}


void Board::undoMove(Move& move){
 grid[move.from.row][move.from.col] = grid[move.to.row][move.to.col];
 grid[move.to.row][move.to.col] = move.captured;

 grid[move.from.row][move.from.col]->setPosition(move.from.row,move.from.col);
}


Board:: ~Board(){
  for (int i=0;i<8;i++){
    for (int j=0;j<8;j++){
      if (grid[i][j]!= nullptr){
        delete(grid[i][j]);
      }
    }
  }
}