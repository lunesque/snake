#include "Grid.hpp"
#include <iostream>
#include <algorithm>
#include <ctime>

Grid::Grid(int width, int height, std::string map) : width {width}, height {height}
{
  if (map == "")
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
  } else 
  {
    blocks = std::vector<char>(width*height,' ');
    for (int i {0}; i < width*height; i++)
    {
      blocks[i] = map[i];
    }
  }
}

bool Grid::isWall(Position pos)
{
  int i {pos.y*width + pos.x};
  if (blocks[i] == '#') 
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
      if (i % width == width-1) 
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

Position Grid::spawnFood(Snake snake)
{
  std::srand(std::time(nullptr));
  int random_int {std::rand() % (width*height)};
  Position food {random_int%width, random_int/width};
  while (
    blocks[random_int] == '#'
    || std::find(snake.getBody().begin(), snake.getBody().end(), food) != snake.getBody().end())
  {
    random_int = std::rand() % (width*height);
    food = Position{random_int%width, random_int/width};
  }
  return food;
}