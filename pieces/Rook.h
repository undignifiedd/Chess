#pragma once
#include "Piece.h"

class Rook: public Piece{

  public:
  Rook(char color, int row, int col):
  Piece(color,row,col){}

  std::vector<Position> getPossibleMoves(const Board & board) const override;
};