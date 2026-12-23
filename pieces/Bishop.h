#pragma once
#include "Piece.h"

class Bishop: public Piece{

  public:
  Bishop(char color, int row, int col, char symbol):
  Piece(color,row,col, symbol){}

  std::vector<Position> getPossibleMoves(const Board & board) const override;
  char getSymbol() const override{
    return symbol;
  }
}; 