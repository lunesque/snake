#include "Grid.hpp"
#include <iostream>
#include <algorithm>
#include <ctime>

Grid::Grid(int width, int height) : width {width}, height {height}
{
  blocks = std::vector<char>(width*height,' ');
  for (int i{0}; i < width*height; i++)
  {
    if (i%width == 0 || i%width == width-1 ||  i/width == 0 || i/width == height - 1)
    {
      blocks[i] = '#';
    }    
    else blocks[i] = ' ';
  }
}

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
  for (int i {0}; i<width*height; i++)
  {
    Position currentPos {i%width, i/width};
    if (blocks[i] == '#')
    {
      std::cout << blocks[i];
      if (blocks[i] % width == width-1) 
        std::cout << '\n';
    } else 
    {
      if (std::find(snake.getBody().begin(), snake.getBody().end(), currentPos) != snake.getBody().end())
      {
        if (currentPos == snake.getHead()) std::cout << "O";
        else std::cout << "o";
      } else if (currentPos == food)
      {
        std::cout << ".";
      }
      else std::cout << blocks[i];
    }
  }
};

Position Grid::spawnFood()
{
  std::srand(std::time(nullptr));
  int random_int {std::rand() % (width*height)};
  return Position {random_int%width, random_int/width};
}