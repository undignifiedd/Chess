#pragma once
#include "Piece.h"

class Queen: public Piece{

  public:
  Queen(char color, int row, int col,char symbol):
  Piece(color,row,col,symbol){}

  std::vector<Position> getPossibleMoves(const Board & board) const override;

  
  char getSymbol() const override{
    return symbol;
  }
};