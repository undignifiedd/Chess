#pragma once
#include "Piece.h"

class King: public Piece{

  public:
  King(char color, int row, int col):
  Piece(color,row,col){}

  std::vector<Position> getPossibleMoves(const Board & board) const override;
};