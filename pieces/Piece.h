#pragma once
#include <vector>


struct Position{
  int row;
  int col;
};

class Board;  //reference to the board so that the Piece can know the rough condition of the board

//protected color and position variables with public getters. 
class Piece{
  protected:
  char color;
  int row;
  int col;
  void addMoves(const Board& board, const int directions[][2], int numDirs,
              std::vector<Position>& moves, bool slide) const;

  public:
    Piece(char color, int row,  int col)
    : color(color), row(row), col(col){}
    
  virtual ~Piece() = default;


  int getRow() const{
    return row;
  }

  int getCol() const{
    return col;
  }

  char getColor() const{
    return color;
  }

  Position getPosition() const{
    return Position{row,col};
  }

  void setPosition(int r, int c){
    row = r;
    col = c;
  }
  virtual std::vector<Position> getPossibleMoves(const Board &board) const = 0;


};