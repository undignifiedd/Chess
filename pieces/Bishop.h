#pragma once
#include "Piece.h"

class Bishop: public Piece{

  public:
  Bishop(char color, int row, int col):
  Piece(color,row,col){}

  std::vector<Position> getPossibleMoves(const Board & board) const override;
};