#pragma once
#include "pieces/Piece.h"

struct Move{
  Position from;
  Position to;
  Piece* captured = nullptr;
};