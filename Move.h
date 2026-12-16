#pragma once
#include "Piece.h"
#include <memory>

struct Move{
  Position from;
  Position to;
  std::unique_ptr<Piece> captured;
};