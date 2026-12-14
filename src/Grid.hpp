#pragma once
#include "Position.hpp"
#include "Snake.hpp"

class Grid 
{
private:
  int width {};
  int height {};

public:
  Grid(int width, int height);
  
  int getWidth();
  int getHeight();
  bool isInsideGrid(Position pos);

  void draw(Snake snake, Position food);
  void redraw(Snake snake, Position food);
  Position spawnFood();
};