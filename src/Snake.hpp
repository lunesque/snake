#pragma once
#include "Position.hpp"
#include <vector>

enum Direction {
  Up,
  Down,
  Left,
  Right
};

struct Snake {
  Position initialPosition {};
  unsigned int initialSize {3};
  std::vector<Position> body {};
  unsigned int score {0};
  Direction direction {Direction::Up};

  Snake(Position pos, unsigned int size);

  Position const& getHead();
  std::vector<Position> const& getBody();
  unsigned int const& getScore();

  Position getNextStep();
  void moveOneStep(bool grow = false);
  void setDirection(Direction new_direction);
  void reset();
};