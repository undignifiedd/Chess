#include "King.h"
#include "Board.h"

std::vector <Position> King:: getPossibleMoves(const Board& board) const{
  std::vector<Position> moves;

  const int directions [8][2] = {{1,1}, {1,-1}, {-1,1} , 
  {-1,-1}, {1,0}, {0,1}, {-1,0}, {0,-1}};
  bool slide = false;
  addMoves(board, directions, 8, moves, slide);
  
  char enemy = (color == 'W') ? 'B' : 'W';

if (!hasMoved && !board.isSquareAttacked(row, col, enemy)) {

  // king side: rook on col 7
  Piece* rook = board.getPieceAt(row, 7);
  if (rook != nullptr && rook->getSymbol() == 'R' &&
      rook->getColor() == color && !rook->getHasMoved() &&
      board.isEmpty(row, 5) && board.isEmpty(row, 6) &&
      !board.isSquareAttacked(row, 5, enemy) &&
      !board.isSquareAttacked(row, 6, enemy)) {
    moves.push_back({row, 6});
  }

  Piece* rook2 = board.getPieceAt(row,0);
  if (rook2 !=nullptr && rook2->getSymbol()=='R' &&
      rook2->getColor()==color && !rook2->getHasMoved() &&
      board.isEmpty(row,1) && board.isEmpty(row,2) && board.isEmpty(row,3)
      && !board.isSquareAttacked(row,2, enemy) && !board.isSquareAttacked(row,3, enemy)){
        moves.push_back({row,2});
      }

}
  return moves;
}