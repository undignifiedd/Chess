#include "Knight.h"
#include "Board.h"

std::vector<Position> Knight:: getPossibleMoves(const Board & board) const{

  std::vector<Position> moves;

  const int directions [8][2] = {{2,1}, {2,-1}, {-2,1} , 
  {-2,-1}, {1,2}, {1,-2}, {-1,2}, {-1,-2}};

  bool slide = false;

  addMoves(board, directions, 8, moves, slide);

  return moves;
}