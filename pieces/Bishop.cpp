#include "Bishop.h"
#include "Board.h"

std::vector<Position> Bishop::getPossibleMoves(const Board& board) const {
    std::vector<Position> moves;
    bool slide = true;

    const int directions[4][2] = {{1,1}, {1,-1}, {-1,1}, {-1,-1}};
    addMoves(board,directions,4, moves, slide);
    return moves;
}