#pragma once
#include "Resources.hpp"
#include "CTile.hpp"
#include <vector>

/** A structure to represent the info provided by the game */
struct MoveInfo{
    /** The coordinates of the PacMan */
    Coords playerCoords;
    /** The array of free directions around the CPlayer */
    const int * freeDirections;
    /** The number of free directions */
    int numberOfFree;
    /** The map of the game */
    std::vector< std::vector<CTile *> > & map;
    /**
     * @brief Construct a new Move Info object
     * 
     * @param playerCoords      the coordinates of the PacMan
     * @param freeDirections    the array of free directions
     * @param map               the map of the game
     */
    MoveInfo(Coords playerCoords, const int * freeDirections, std::vector< std::vector<CTile *> > & map);
};