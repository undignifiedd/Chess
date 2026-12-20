#pragma once
#include "pieces/Piece.h"
#include "Move.h"
#include <vector>


class Board{
  private:
  Piece* grid[8][8] = {};

  public:
  Board();
  Board(const Board&) = delete;
  Board& operator=(const Board&) = delete;

  bool inBounds(int row, int col) const;
  bool isEmpty(int row, int col) const;
  Piece* getPieceAt (int row, int col) const;
  void makeMove (Move& move);
  void undoMove (Move& move);
  std::vector<Position> getLegalMoves(const Piece& piece) const;
  ~Board();
};
