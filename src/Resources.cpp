#include "Resources.hpp"

Coords::Coords(int x1, int y1)
: x(x1),
  y(y1)
{}

bool Coords::operator==(const Coords & other) const
{
    return this->x == other.x && this->y == other.y;
}

bool Coords::operator!=(const Coords & other) const
{
    return !( (*this) == other); 
}

