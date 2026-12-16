#pragma once
#include "Position.hpp"
#include "Snake.hpp"

struct Grid 
{
  int width {};
  int height {};

  Grid(int width, int height);
  
  bool isWall(Position pos);
  void draw(Snake snake, Position food);
  Position spawnFood();
};