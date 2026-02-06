#pragma once

#include "CPlayer.hpp"

/** An abstract class of ghosts */
class Ghost : virtual public CPlayer
{
public:
    /**
     * @brief Construct a new Ghost object.
     * 
     */
    Ghost();
    /**
     * @brief Destroy the Ghost object.
     * 
     */
    virtual ~Ghost();
    /**
     * @brief Spawn ghost on the beginning coordinates.
     * 
     * @param board the board to write into
     */
    void spawn(Board & board) override;
    /**
     * @brief Make the given ghost eatable.
     * 
     */
    void makeEatable();
    /**
     * @brief End eatable mode for the given ghost.
     * 
     */
    void endEatable();
    /**
     * @brief Check whether ghost can be eaten.
     * 
     * @return true     if yes
     * @return false    otherwise
     */
    bool isEatable();
    /**
     * @brief Calculate the next move of the ghost in eatable mode.
     * 
     * @param moveInfo the info provided by the game
     */
    void scaredMove(MoveInfo & moveInfo);
    /**
     * @brief Set the Start Cycle for the ghost (spawning).
     * 
     * @param start the number of cycles after which ghost can be spawned
     */
    void setStartCycle(size_t start);
    /** static variable of spawn point */
    static Coords spawnPoint;
protected:
    /** A boolean, whether it is possible to eat the ghost */
    bool m_eatable;
    /** A number of cycles after which ghost can be spawned */
    size_t m_startCycle;
    /** A color of the ghost in eatable mode */
    int  m_eatableColor;
    /** The count of cycles during eatable mode */
    size_t m_cycleCount;
    /** The actual count of cycles */
    size_t m_spawnCount;
    /**
     * @brief An abstract method to calculate the next move. 
     * 
     */
    virtual void calculateMove(MoveInfo & moveInfo) = 0;
};
