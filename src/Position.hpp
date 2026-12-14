#pragma once

struct Position
{
  int x {0};
  int y {0};
};

bool operator==(Position const& a, Position const& b);