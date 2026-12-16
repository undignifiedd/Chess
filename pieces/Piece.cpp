#include "Piece.h"
#include "Board.h"

void Piece::addMoves(const Board &board,
                     const int directions[][2], int numDirs,
                     std::vector<Position> &moves, bool slide) const
{
  for (int i = 0; i < numDirs; i++)
  {
    int r = row + directions[i][0];
    int c = col + directions[i][1];

    if (slide)
    {
      while (board.inBounds(r, c))
      {
        const Piece *other = board.getPieceAt(r, c);

        if (other == nullptr)
        {
          moves.push_back({r, c});
        }
        else
        {
          if (other->getColor() != color)
          {
            moves.push_back({r, c});
          }
          break;
        }

        r += directions[i][0];
        c += directions[i][1];
      }
    }
    else if (board.inBounds(r, c))
    {
      const Piece *other = board.getPieceAt(r, c);
      if (other == nullptr || other->getColor() != color)
      {
        moves.push_back({r, c});
      }
    }
  }
}
