#pragma once
#include "Piece.h"

class Knight: public Piece{

  public:
  Knight(char color, int row, int col):
  Piece(color,row,col){}

  std::vector<Position> getPossibleMoves(const Board & board) const override;
};