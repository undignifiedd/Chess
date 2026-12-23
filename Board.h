#pragma once
#include "pieces/Piece.h"
#include "Move.h"
#include <vector>


class Board{
  private:
  Piece* grid[8][8] = {};
  Position enPassantTarget = {-1,-1};   // square a pawn just skipped over, {-1,-1} if none
  Piece* createPiece(char type, char color, int row, int col);
  public:
  Board();
  Board(const Board&) = delete;
  Board& operator=(const Board&) = delete;

  bool inBounds(int row, int col) const;
  bool isEmpty(int row, int col) const;
  Piece* getPieceAt (int row, int col) const;
  Position getEnPassantTarget() const;
  bool isPromotion(const Move& move) const;
  void makeMove (Move& move);
  void undoMove (Move& move);
  std::vector<Position> getLegalMoves(const Piece& piece);
  Piece *findKing(char color) const;
  bool isSquareAttacked(int row, int col, char byColor) const;
  bool isInCheck(char color) const;
  bool hasAnyLegalMove(char color);
  ~Board();
};
