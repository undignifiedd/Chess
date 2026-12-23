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
  char symbol;
  int row;
  int col;
  bool hasMoved = false;

  void addMoves(const Board& board, const int directions[][2], int numDirs,
              std::vector<Position>& moves, bool slide) const;

  public:
    Piece(char color, int row,  int col, char symbol)
    : color(color), row(row), col(col), symbol(symbol){}
    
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

  bool getHasMoved(){
    return hasMoved;
  }

  void setHasMoved(bool answer){
    hasMoved = answer;
  }

  virtual std::vector<Position> getPossibleMoves(const Board &board) const = 0;
  virtual char getSymbol() const = 0;


};