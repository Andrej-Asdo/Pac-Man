#pragma once

#include "CPlayer.hpp"

/** Dedault value of the lives for the PacMan */
const size_t LIVES = 3;

/** A class to represent the player (PacMan) */
class Player : public CPlayer
{
public:
    /**
     * @brief Construct a new Player object.
     * 
     * @param x         coordinate x
     * @param y         coordinate y
     * @param points    number of points achieved (by default 0)
     */
    Player(int x, int y, size_t points = 0);
    /**
     * @brief Destroy the Player object.
     * 
     */
    ~Player() override;
    /**
     * @brief Move the player.
     * 
     * @param moveInfo  the info provided by the game
     */
    void move(MoveInfo & moveInfo) override;
    /**
     * @brief Change the direction the player goes.
     * 
     * @param direction  new direction
     */
    void changeDirection(int direction);
    /**
     * @brief Get the remaining Lives.
     * 
     * @return size_t the number of remaining lives
     */
    size_t getLives();
    /**
     * @brief Get the number of collected dots.
     * 
     * @return size_t the dots collected
     */
    size_t getPoints();
    /**
     * @brief Get the All Points achieved.
     * 
     * @return size_t all the points achieved.
     */
    size_t getAllPoints();
    /**
     * @brief Add 1 points (collected a dot).
     * 
     */
    void addPoint();
    /**
     * @brief Add points after collecting a bonus.
     * 
     */
    void addBonus();
    /**
     * @brief Loose 1 life after getting caught.
     * 
     */
    void looseLife();
    /**
     * @brief Get teleported.
     * 
     * @param width the width of the game
     */
    void teleport(int width);
    /**
     * @brief Set the PacMan's Lives.
     * 
     * @param lives the number of lives to be set
     */
    void setLives(size_t lives);
    /**
     * @brief Set the Bonus Points.
     * 
     * @param points the number of points to be set
     */
    void setBonusPoints(size_t points);
private:
    /** The number of points achieved */ 
    size_t m_points;
    /** The number of bonuses achieved */
    size_t m_bonuses;
    /** The number of lives remaining */
    size_t m_lives;
};
