#include "Queen.h"
#include "Board.h"

std::vector<Position> Queen::getPossibleMoves(const Board & board) const{

  std::vector<Position> moves;

  const int directions [8][2] = {{1,1}, {1,-1}, {-1,1} , 
  {-1,-1}, {1,0}, {0,1}, {-1,0}, {0,-1}};

  bool slide = true;

  addMoves(board, directions, 8, moves, slide);

  return moves;
}