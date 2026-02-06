#pragma once

#include "Ghost.hpp"
#include <set>
#include <queue>
#include <map>

/** A class to reperesent the hard ghost */
class GhostHard : public Ghost
{
public:
    /**
     * @brief Construct a new Ghost Hard object.
     * 
     * @param x coordinate x
     * @param y coordinate y
     */
    GhostHard(int x, int y);
    /**
     * @brief Destroy the Ghost Hard object.
     * 
     */
    ~GhostHard() override;
    /**
     * @brief Move the ghost.
     * 
     */
    void move(MoveInfo & moveInfo) override;
private:
     /**
     * @brief An algorithm to decide the next move. Based on BFS algorithm.
     * 
     */
    void calculateMove(MoveInfo & moveInfo) override;
    /**
     * @brief Find the path by BFS
     * 
     * @param moveInfo      the info provided by the game.
     * @param predecesors   the map of predecessors and followers
     * @return true         the path exists
     * @return false        otherwise
     */
    bool findByBFS(MoveInfo & moveInfo, std::map< std::pair<int, int> , std::pair<int, int> > & predecesors);
};