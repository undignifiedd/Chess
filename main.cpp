#include <iostream>
#include "Board.h"
using namespace std;

int main() {
    Board board;
    const Piece* p = board.getPieceAt(1, 4);
    for (const Position& m : p->getPossibleMoves(board)) {
        cout << "(" << m.row << "," << m.col << ")\n";
    }
}