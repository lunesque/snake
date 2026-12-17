#pragma once
#include "Position.hpp"
#include "Snake.hpp"
#include <vector>
#include <string>

struct Grid 
{
  int width {10};
  int height {10};
  std::vector<char> blocks {};

  Grid(int width, int height, std::string map = "");
  
  bool isWall(Position pos);
  void draw(Snake snake, Position food);
  Position spawnFood(Snake snake);
};