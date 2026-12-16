#pragma once
#include "Piece.h"

class Pawn: public Piece{

  public:
  Pawn(char color, int row, int col):
  Piece(color,row,col){}

  std::vector<Position> getPossibleMoves(const Board & board) const override;
  
};