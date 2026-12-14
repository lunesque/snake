#include "Position.hpp"

bool operator==(Position const& a, Position const& b) {
  return a.x == b.x && a.y == b.y;
}