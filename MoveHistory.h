#pragma once

#include "structures/Stack.h"
#include "structures/LinkedList.h"
#include "Move.h"

class MoveHistory{

  Stack<Move> playHistory;
  LinkedList<Move> viewHistory;

  public:
  MoveHistory(){}

  ~MoveHistory(){
    // captured pieces still on the stack were never put back on the board,
    // so nobody else will delete them
    while (!playHistory.isEmpty()){
      Move m = playHistory.pop();
      delete m.captured;
      delete m.pawnPromoted;
    }
  }

  void recordMove(Move m){   // call this AFTER board.makeMove(m)
    playHistory.push(m);
    viewHistory.add(m);
  }

  Move undoMove(){
    Move m = playHistory.pop();
    viewHistory.removeLast();
    return m;   // so the caller can do board.undoMove(m)
  }
};