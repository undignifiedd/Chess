#include "King.h"
#include "Board.h"

std::vector <Position> King:: getPossibleMoves(const Board& board) const{
  std::vector<Position> moves;

  const int directions [8][2] = {{1,1}, {1,-1}, {-1,1} , 
  {-1,-1}, {1,0}, {0,1}, {-1,0}, {0,-1}};
  bool slide = false;
  addMoves(board, directions, 8, moves, slide);
  
  return moves;
}