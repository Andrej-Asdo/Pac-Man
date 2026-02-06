#pragma once

/** A structure to represent the coordinates of objects in the console */
struct Coords{
    /** An x coordinate of an object */
    int x;
    /** A y coordinate of an object */
    int y;

    /**
     * @brief Construct a new Coords object.
     * 
     * @param x coordinate x
     * @param y coordinate y
     */
    Coords(int x, int y);
    /**
     * @brief Check if 2 coordinates are equal.
     * 
     * @param other  the other coordinate
     * @return true  if they are equal
     * @return false otherwise
     */
    bool operator == (const Coords & other) const;
    /**
     * @brief Check if 2 coordinates are not equal.
     * 
     * @param other  the other coordinate
     * @return true  if they are not equal
     * @return false otherwise
     */
    bool operator != (const Coords & other) const;
};

