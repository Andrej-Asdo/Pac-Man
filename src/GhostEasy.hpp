#pragma once

#include "Ghost.hpp"
#include <cstdlib>

/** A class to reperesent the easy ghost */
class GhostEasy : public Ghost
{
public:
    /**
     * @brief Construct a new Ghost Easy object.
     * 
     * @param x coordinate x
     * @param y coordinate y
     */
    GhostEasy(int x, int y);
    /**
     * @brief Destroy the Ghost Easy object.
     * 
     */
    ~GhostEasy() override;
    /**
     * @brief Move the ghost.
     * 
     */
    void move(MoveInfo & moveInfo) override;
private:
    /**
     * @brief An algorithm to decide the next move. based on moving in random direction.
     * 
     */
    void calculateMove(MoveInfo & moveInfo) override;
};
