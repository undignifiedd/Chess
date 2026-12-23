#pragma once
#include "pieces/Piece.h"

struct Move{
  Position from;
  Position to;
  Piece* captured = nullptr;
  bool castling = false;
  bool enpassant = false;
  bool promote = false;
  char promoteTo = ' ';
  Piece *pawnPromoted = nullptr;
  bool hasMoved = false;
   Position prevEnPassant = {-1,-1};   // board's en passant target before this move
};