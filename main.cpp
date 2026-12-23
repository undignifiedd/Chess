#include <iostream>
#include "Board.h"
#include "Move.h"
#include "structures/Stack.h"
#include "structures/LinkedList.h"
#include "MoveHistory.h"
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
  MoveHistory history;
  char turn = 'W';
  bool running = true;

  Board test;
  Move m1; Move m2; Move m3; Move m4;

  m1.from ={1,5}; m1.to = {2,5};
  m2.from = {6,4}; m2.to = {4,4};
  m3.from = {1,6};m3.to = {3,6};
  m4.from = {7,3}; m4.to = {3,7};

  cout<<test.hasAnyLegalMove('W');

  test.makeMove(m1);
  test.makeMove(m2);
  test.makeMove(m3);
  test.makeMove(m4);

  cout<<test.isInCheck('W');
  cout<<test.hasAnyLegalMove('W');

  /*while (running){

    // 1. show the board

    // 2. read input for the player whose turn it is

    // 3. handle commands (undo, quit)

    // 4. validate the move

    // 5. play it: board.makeMove(m); history.recordMove(m);

    // 6. check if the game is over

    // 7. switch the turn
    turn = (turn == 'W') ? 'B' : 'W';
  }
    */
    return 0;
}