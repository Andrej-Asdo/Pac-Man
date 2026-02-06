#include "MoveInfo.hpp"

MoveInfo::MoveInfo(Coords playerCoords, const int * freeDirections, std::vector< std::vector<CTile *> > & map)
: playerCoords(playerCoords),
  freeDirections(freeDirections),
  numberOfFree(0),
  map(map)
{
    /* Calculate number of free directions */
    for(int i = 0; i < 4; ++i)
    {
        if(freeDirections[i] == 1)
            ++numberOfFree;
    }
}