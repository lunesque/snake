#include <vector>
#include "Snake.hpp"

Snake::Snake(Position pos, unsigned int size)
  : initialPosition {pos}, initialSize {size}, body {pos}
{
  for (int i {1}; i < size; ++i)
  {
    Position new_pos {pos.x, pos.y + i};
    body.push_back(new_pos);
  }
}

Position const& Snake::getHead() {
  return body[0];
}

std::vector<Position> const& Snake::getBody()
{
  return body;
}

unsigned int const& Snake::getScore()
{
  return score;
}

Position Snake::getNextStep()
{
  Position nextStep {body[0]};
  switch (direction)
  {
    case Direction::Up:
      nextStep.y--;
    break;

    case Direction::Down:
      nextStep.y++;
    break;

    case Direction::Left:
      nextStep.x--;
    break;

    case Direction::Right:
      nextStep.x++;
    break;
  }
  return nextStep;
}

void Snake::moveOneStep(bool grow)
{
  Position nextStep {Snake::getNextStep()};
  Position lastStep {body[body.size()-1]};

  Position oldPos {body[0]};
  Position nextPos {body[0]};
  for (int i{0}; i < body.size(); i++)
  {
    oldPos = body[i];
    if (i == 0)
    {
      body[i] = nextStep;
    } else
    {
      body[i] = nextPos;
      nextPos = oldPos;
      lastStep = oldPos; // save position of last snake segment before move  
    }
  }
  if (grow)
  {
    // add a segment to the end of snake using saved position
    body.push_back(lastStep);
  }
}

void Snake::setDirection(Direction new_direction)
{
  if (
    (direction == Direction::Up && new_direction != Direction::Down)
    || (direction == Direction::Down && new_direction != Direction::Up)
    || (direction == Direction::Left && new_direction != Direction::Right)
    || (direction == Direction::Right && new_direction != Direction::Left)
  )
  direction = new_direction;
}

void Snake::reset()
{
  body[0] = initialPosition;
  direction = Direction::Up;
  score = 0;
  for (int i {1}; i < initialSize; ++i)
  {
    Position new_pos {initialPosition.x, initialPosition.y + i};
    body[i] = new_pos;
  }
}
