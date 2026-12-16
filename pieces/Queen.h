#pragma once
#include "Piece.h"

class Queen: public Piece{

  public:
  Queen(char color, int row, int col):
  Piece(color,row,col){}

  std::vector<Position> getPossibleMoves(const Board & board) const override;
};