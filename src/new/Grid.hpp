#pragma once
#include "Position.hpp"
#include "Snake.hpp"
#include <vector>

struct Grid 
{
  int width {10};
  int height {10};
  std::vector<char> blocks {};

  Grid(int width, int height);
  
  int getWidth();
  int getHeight();
  bool isInsideGrid(Position pos);

  void draw(Snake snake, Position food);
  void redraw(Snake snake, Position food);
  Position spawnFood();
};