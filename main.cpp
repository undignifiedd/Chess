#include <iostream>
#include "Board.h"
#include "Move.h"
using namespace std;

void show(Board& b, int r, int c) {
    Piece* p = b.getPieceAt(r, c);
    cout << "(" << r << "," << c << "): ";
    if (p == nullptr) cout << "empty";
    else cout << "piece, stored pos (" << p->getRow() << "," << p->getCol() << ")";
    cout << endl;
}

int main() {
    Board board;

    // Test 1: normal move + undo
    cout << "--- Test 1 ---" << endl;
    Move m;
    m.from.row = 1; m.from.col = 4;
    m.to.row = 3;   m.to.col = 4;

    cout << "before:" << endl;
    show(board, 1, 4); show(board, 3, 4);

    board.makeMove(m);
    cout << "after makeMove:" << endl;
    show(board, 1, 4); show(board, 3, 4);

    board.undoMove(m);
    cout << "after undoMove:" << endl;
    show(board, 1, 4); show(board, 3, 4);

    // Test 2: capture + undo
    cout << "--- Test 2 ---" << endl;
    Move c;
    c.from.row = 1; c.from.col = 4;
    c.to.row = 7;   c.to.col = 4;

    Piece* king = board.getPieceAt(7, 4);

    board.makeMove(c);
    cout << "captured is the king? " << (c.captured == king ? "YES" : "NO") << endl;
    show(board, 1, 4); show(board, 7, 4);

    board.undoMove(c);
    cout << "king restored? " << (board.getPieceAt(7, 4) == king ? "YES" : "NO") << endl;
    show(board, 1, 4); show(board, 7, 4);

    return 0;
}