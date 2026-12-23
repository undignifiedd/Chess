#include "Pawn.h"
#include "Board.h"

std::vector<Position> Pawn::getPossibleMoves(const Board & board) const{

  std::vector<Position> moves;
  int forward = color == 'W'? 1: -1;
  int startRow = color == 'W'? 1:6;

  int r = row+forward;
  
  if (board.inBounds(r,col) && board.isEmpty(r,col)){
    moves.push_back({r,col});

    int r2 = row +2*forward;
    if (row == startRow && board.isEmpty(r2,col)){
      moves.push_back({r2,col});
    }
  }

  // diagonal captures, only if an enemy is there
  for (int dc = -1; dc<=1; dc +=2){
    int c = col+dc;
    if (board.inBounds(r,c)){
      const Piece* other = board.getPieceAt(r,c);
      if (other!=nullptr && other->getColor() != color){
         moves.push_back({r,c});
      }
    }

    //en passant
    Position target = board.getEnPassantTarget();
      const Piece* beside = board.getPieceAt(row,c);
      if (target.row == r && target.col == c && beside!=nullptr &&
          beside->getSymbol() == 'P' && beside->getColor() != color){
         moves.push_back({r,c});
  }

  return moves;
}