#include "Board.h"
#include "Rook.h"
#include "Queen.h"
#include "Bishop.h"
#include "Knight.h"
#include "King.h"
#include "Pawn.h"
#include <cstdlib>
#include <vector>

Board:: Board(){
  //White pieces
grid[0][0] = new Rook('W',0,0,'R');
grid[0][7] = new Rook('W',0,7,'R');
grid[0][1] = new Knight('W', 0,1, 'N');
grid[0][6] = new Knight('W', 0, 6, 'N');
grid[0][2] = new Bishop('W', 0, 2, 'B');
grid[0][5] = new Bishop('W', 0, 5, 'B');
grid[0][3] = new Queen('W', 0, 3, 'Q');
grid[0][4] = new King('W', 0, 4, 'K');
//Black pieces
grid[7][7] = new Rook('B',7,7,'R');
grid[7][0] = new Rook('B',7,0,'R');
grid[7][1] = new Knight('B', 7, 1,'N');
grid[7][6] = new Knight('B', 7, 6,'N');
grid[7][2] = new Bishop('B', 7, 2,'B');
grid[7][5] = new Bishop('B', 7, 5, 'B');
grid[7][3] = new Queen('B', 7, 3, 'Q');
grid[7][4] = new King('B', 7, 4, 'K');

//Pawns
char c = 'W';
for (int i=1; i<7; i+=5){
  for (int j=0;j<8;j++){
    grid[i][j] = new Pawn(c,i,j,'P');
  }
  c = 'B';
}

}
bool Board:: inBounds (int row, int col) const{
  if (row>7 || row<0 || col>7 ||col<0){
    return false;
  }
  return true;
}

bool Board:: isEmpty(int row, int col) const{
   return grid[row][col] == nullptr;
}

Piece* Board:: getPieceAt(int row, int col) const{
  Piece * current = grid[row][col];
  return current;
}

Position Board:: getEnPassantTarget() const{
  return enPassantTarget;
}

bool Board:: isPromotion(const Move& move) const{
  Piece * piece = grid[move.from.row][move.from.col];
  int lastRow = piece->getColor() == 'W'? 7:0;
  return piece->getSymbol() == 'P' && move.to.row == lastRow;
}

Piece* Board:: createPiece(char type, char color, int row, int col){
  switch(type){
    case 'R': return new Rook(color,row,col,'R');
    case 'B': return new Bishop(color,row,col,'B');
    case 'N': return new Knight(color,row,col,'N');
    default: return new Queen(color,row,col,'Q');
  }
}

void Board::makeMove(Move& move){

  Piece * piece = grid[move.from.row][move.from.col];
  move.castling = piece->getSymbol() == 'K' &&
                std::abs(move.to.col - move.from.col) == 2; 
    if (move.castling){
     int rookFrom = move.to.col ==6? 7:0;
     int rookTo = move.to.col ==6? 5:3;
     Piece * rook = grid[move.from.row][rookFrom];
     Move moveRook;
     moveRook.to = {move.from.row,rookTo};
     moveRook.from = {move.from.row, rookFrom};

     
    grid[moveRook.to.row][moveRook.to.col] = grid[moveRook.from.row][moveRook.from.col];
    grid[moveRook.from.row][moveRook.from.col] = nullptr;

    grid[moveRook.to.row][moveRook.to.col]->setPosition(moveRook.to.row, moveRook.to.col);
    grid[move.from.row][rookTo]->setHasMoved(true);

    }

    // en passant is a pawn changing column onto an empty square
    move.enpassant = piece->getSymbol() == 'P' &&
                     move.from.col != move.to.col &&
                     grid[move.to.row][move.to.col] == nullptr;
    move.promote = isPromotion(move);

    // remember the old target for undo, then clear it (it only lasts one move)
    move.prevEnPassant = enPassantTarget;
    enPassantTarget = {-1,-1};

    // 1. whatever is captured gets taken off the board (null if nothing)
    if (move.enpassant){
      // the captured pawn is beside us, not on the destination
      move.captured = grid[move.from.row][move.to.col];
      grid[move.from.row][move.to.col] = nullptr;
    }
    else{
      move.captured = grid[move.to.row][move.to.col];
      grid[move.to.row][move.to.col] = nullptr;
    }

    // 2. move the piece from -> to
    grid[move.to.row][move.to.col] = grid[move.from.row][move.from.col];
    grid[move.from.row][move.from.col] = nullptr;

    // 3. keep the piece's own row/col in sync
    grid[move.to.row][move.to.col]->setPosition(move.to.row, move.to.col);

    Piece* p = grid[move.to.row][move.to.col];
    move.hasMoved = p->getHasMoved();
    p->setHasMoved(true); 

    // a double step lets the enemy capture en passant on the very next move
    if (piece->getSymbol() == 'P' && std::abs(move.to.row - move.from.row) == 2){
      enPassantTarget = {(move.from.row + move.to.row)/2, move.from.col};
    }

    // promotion: the pawn is kept in the move for undo, a new piece takes its place
    if (move.promote){
      if (move.promoteTo != 'R' && move.promoteTo != 'B' && move.promoteTo != 'N'){
        move.promoteTo = 'Q';
      }
      move.pawnPromoted = p;
      grid[move.to.row][move.to.col] = createPiece(move.promoteTo, p->getColor(), move.to.row, move.to.col);
      grid[move.to.row][move.to.col]->setHasMoved(true);
    }
}


void Board::undoMove(Move& move){
  if (move.castling) {
  int row = move.from.row;
  int rookFrom = (move.to.col == 6) ? 7 : 0;   // original corner
  int rookTo   = (move.to.col == 6) ? 5 : 3;   // where it is now

  Piece* rook = grid[row][rookTo];
  grid[row][rookFrom] = rook;
  grid[row][rookTo] = nullptr;
  rook->setPosition(row, rookFrom);
  rook->setHasMoved(false);
  }

  // promotion: throw the new piece away and bring the pawn back
  if (move.promote){
    delete grid[move.to.row][move.to.col];
    grid[move.to.row][move.to.col] = move.pawnPromoted;
  }

 grid[move.from.row][move.from.col] = grid[move.to.row][move.to.col];
 if (move.enpassant){
   // the captured pawn goes back beside us, the destination stays empty
   grid[move.to.row][move.to.col] = nullptr;
   grid[move.from.row][move.to.col] = move.captured;
 }
 else{
   grid[move.to.row][move.to.col] = move.captured;
 }
 grid[move.from.row][move.from.col]->setPosition(move.from.row,move.from.col);

 grid[move.from.row][move.from.col]->setHasMoved(move.hasMoved);
 enPassantTarget = move.prevEnPassant;
}


Piece* Board::findKing(char color) const{
  
    for (int i=0;i<8;i++){
      for (int j=0; j<8; j++){
        Piece* current = grid[i][j];
        if (current!=nullptr && current->getColor() == color && current->getSymbol() == 'K'){
          return current;
        }
    }
}
return nullptr;
}


bool Board::isSquareAttacked(int row, int col, char byColor) const {
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      Piece* current = grid[i][j];
      if (current == nullptr || current->getColor() != byColor) {
        continue;
      }

      if (current->getSymbol() == 'K'){
        if (std::abs(row-i) <=1 &&std::abs(col-j)<=1){
          return true;
        }
        continue;
      }
      if (current->getSymbol() == 'P') {
        int forward = (byColor == 'W') ? 1 : -1;
        if (row == i + forward && (col == j - 1 || col == j + 1)) {
          return true;
        }
        continue;   // never use a pawn's normal moves as attacks
      }

      std::vector<Position> moves = current->getPossibleMoves(*this);
      for (const Position& p : moves) {
        if (p.row == row && p.col == col) {
          return true;
        }
      }
    }
  }
  return false;
}

bool Board:: isInCheck(char color) const{
  Piece *king = findKing(color);
  char colorOpposite = color=='W'? 'B': 'W';
  if (king!=nullptr && isSquareAttacked(king->getRow(),king->getCol(),colorOpposite)){
    return true;
  }
  return false;
}

std::vector<Position> Board:: getLegalMoves (const Piece& piece){
  std::vector<Position> moves = piece.getPossibleMoves(*this);
  std::vector<Position> legalMoves;
  for (int i=0;i<moves.size();i++){
    Move move;
    move.from.row = piece.getRow(); move.from.col = piece.getCol();
    move.to.row = moves[i].row; move.to.col = moves[i].col;
    makeMove(move);
    if (!isInCheck(piece.getColor())){
      legalMoves.push_back(moves[i]);
    }
  undoMove(move);
  }
  return legalMoves;
}

bool Board:: hasAnyLegalMove(char color){
  for (int i=0;i<8;i++){
    for (int j=0;j<8;j++){
      Piece *current = grid[i][j];
      if (current!=nullptr && current->getColor() == color && getLegalMoves(*current).size()!=0){
        return true;
      }
    }
  }
  return false;
}
Board:: ~Board(){
  for (int i=0;i<8;i++){
    for (int j=0;j<8;j++){
      if (grid[i][j]!= nullptr){
        delete(grid[i][j]);
      }
    }
  }
}

