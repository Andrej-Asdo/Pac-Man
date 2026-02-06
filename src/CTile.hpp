#pragma once

#include <stdio.h>
#include "Resources.hpp"
#include "Board.hpp"

/** Class representing a single object in the console (player, wall, ground, etc.) */
class CTile
{
public:
    /**
     * @brief Construct a new CTile object.
     * 
     * @param x     coordinate x
     * @param y     coordinate y
     * @param type  an ascii char to represent the object in the console
     */
    CTile(int x, int y, chtype type);
    /**
     * @brief Destroy the CTile object.
     * 
     */
    ~CTile();
    /**
     * @brief Get the Type of the tile.
     * 
     * @return chtype the type of the tile
     */
    chtype getType();
    /**
     * @brief Set the Type of the tile.
     * 
     * @param type the type of the tile
     */
    void setType(chtype type);
private:
    /** the coordinates of the tile */
    Coords m_coords;
    /** the symbol to represent in the console */
    chtype m_type;
};
