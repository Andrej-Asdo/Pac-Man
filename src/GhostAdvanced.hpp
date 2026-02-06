#pragma once

#include "Ghost.hpp"
#include "math.h"

/** A class to reperesent the advanced ghost */
class GhostAdvanced : virtual public Ghost
{
public:
    /**
     * @brief Construct a new Ghost Advanced object.
     * 
     * @param x coordinate x
     * @param y coordinate y
     */
    GhostAdvanced(int x, int y);
    /**
     * @brief Destroy the Ghost Advanced object.
     * 
     */
    ~GhostAdvanced() override;
    /**
     * @brief Move the ghost.
     * 
     * @param moveInfo the info provided by the game
     */
    void move(MoveInfo & moveInfo) override;
private:
    /** Alternative direction */
    int m_anotherDirection;
    /**
     * @brief An algorithm to decide the next move. Based on calculating the angle between player and ghost.
     * 
     */
    void calculateMove(MoveInfo & moveInfo) override;
};