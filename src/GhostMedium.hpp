#pragma once

#include "Ghost.hpp"

/** A class to reperesent the hard ghost */
class GhostMedium : public Ghost
{
public:
    /**
     * @brief Construct a new Ghost Medium object.
     * 
     * @param x coordinate x
     * @param y coordinate y
     */
    GhostMedium(int x, int y);
    /**
     * @brief Destroy the Ghost Medium object.
     * 
     */
    ~GhostMedium() override;
    /**
     * @brief Move the ghost.
     * 
     */
    void move(MoveInfo & moveInfo) override;
private:
    /**
     * @brief An algorithm to decide the next move. Based on making a wished x and y direction.
     * 
     */
    void calculateMove(MoveInfo & moveInfo) override;
};