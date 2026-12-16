#pragma once
#include "Piece.h"

struct Move{
  Position from;
  Position to;
  Piece* captured = nullptr;
};