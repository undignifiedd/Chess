#include "Rook.h"
#include "Board.h"

std::vector<Position> Rook:: getPossibleMoves(const Board & board) const{

  std::vector<Position> moves;
  const int directions [4][2] = {{1,0}, {-1,0}, {0,1}, 
  {0,-1}};
  bool slide = true;

  addMoves(board, directions, 4, moves, slide);

  return moves;
}