#include "Grid.hpp"
#include <iostream>
#include <algorithm>
#include <ctime>

Grid::Grid(int width, int height) : width {width}, height {height}
{}

bool Grid::isInsideGrid(Position pos)
{
  if (pos.y > 0 && pos.y < height + 1 && pos.x > 0 && pos.x < width + 1) 
  {
    return true;
  }
  else 
  {
    return false;
  }
}

void Grid::draw(Snake snake, Position food)
{
  // for (int y {height+2}; y > 0; --y) {
  //   if (y == height+2 || y == 1) {
  //     for (int x {width + 2}; x > 0; x--) {
  //       std::cout << "#";
  //     }
  //     std::cout << std::endl;
  //   } else {
  //     std::cout << "#";
  //     for (int x {width}; x > 0; x--) {
  //       for (Position pos : snake.getBody())
  //       {
  //         if (x == pos.x && y == pos.y)
  //         {
  //           std::cout << "o";
  //         }
  //         else 
  //         {
  //           std::cout << " ";
  //         }
  //       }
  //     }
  //     std::cout << "#" << std::endl;
  //   }
  // }
  for (int y {0}; y < height + 2; y++)
  {
    for (int x {0}; x < width + 2; x++)
    {
      Position currentPos {x,y};
      if (!isInsideGrid(currentPos))
      {
        std::cout << "#";
      }
      else 
      {
        if (std::find(snake.getBody().begin(), snake.getBody().end(), currentPos) != snake.getBody().end())
        {
          if (currentPos == snake.getHead()) std::cout << "O";
          else std::cout << "o";
        }
        // for (Position pos : snake.getBody())
        // {
        //   if (pos == currentPos)
        //   {
        //     std::cout << "o";
        //   }
        // }
        else if (currentPos == food)
        {
          std::cout << ".";
        }
        else std::cout << " ";
      }
    }
    std::cout << "\n";
  }
};

Position Grid::spawnFood()
{
  // num = rand() % (max - min + 1) + min;
  std::srand(std::time(nullptr));
  int randX = rand() % (width) + 1;
  int randY = rand() % (height) + 1;
  return Position {randX, randY};
}