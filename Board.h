#pragma once
#include "pieces/Piece.h"
#include "Move.h"
#include <memory>
#include <vector>


class Board{
  private:
  std::unique_ptr<Piece> grid[8][8];

  public:
  Board();

  bool inBounds(int row, int col) const;
  bool isEmpty(int row, int col) const;
  Piece* getPieceAt (int row, int col) const;
  void makeMove (Move& move);
  std::vector<Position> getLegalMoves(const Piece& piece) const;
};
