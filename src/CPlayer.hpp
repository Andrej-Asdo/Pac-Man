#pragma once

#include <stdio.h>
#include <ncurses.h>
#include "Resources.hpp"
#include "Board.hpp"
#include "MoveInfo.hpp"

/* Directions of PacMan and Ghosts */
static const int CPLAYER_RIGHT = 1;
static const int CPLAYER_UP    = 2;
static const int CPLAYER_LEFT  = 3;
static const int CPLAYER_DOWN  = 4;

/** Abstract class represents any character in game */
class CPlayer
{
public:
    /**
     * @brief Construct a new CPlayer object.
     * 
     * @param x         coordinate x
     * @param y         coordinate y
     * @param symbol    symbol of the player
     * @param color     color of the player
     */
    CPlayer(int x,int y,chtype symbol, int color);
    /**
     * @brief Destroy the CPlayer object.
     * 
     */
    virtual ~CPlayer();
    /**
     * @brief Check whether 2 players collided.
     * 
     * @param other     the other player
     * @return true     if the players collided
     * @return false    otherwise
     */
    bool collision(CPlayer * other) const;
    /**
     * @brief Get the Coords of the player.
     * 
     * @return const Coords&    the coordinates of the player.
     */
    const Coords & getCoords() const;
    /**
     * @brief Get the Symbol of the player.
     * 
     * @return const chtype&    the symbol of the player
     */
    const chtype & getSymbol() const;
    /**
     * @brief Get the Begin Coordinates.
     * 
     * @return const Coords& the begin coordinates of the player
     */
    const Coords & getBeginCoords() const;
    /**
     * @brief Move the player by 1.
     * 
     * @param moveInfo info provided by the game to help the player make choice
     */
    virtual void move(MoveInfo & moveInfo) = 0;
    /**
     * @brief Spawn the player at the begining of the game, or when eaten.
     * 
     * @param board the board to write into
     */
    virtual void spawn(Board & board);
    /**
     * @brief Print itself onto a terminal.
     * 
     * @param board the board to write into 
     */
    void print(Board & board);
protected:
    /** coordintes at the beginning of the game */
    Coords m_beginCoords;
    /** current coordinates */
    Coords m_coords;
    /** number in range from 1 to 4 representing direction of player */
    int    m_direction;
    /** ascii symbol of the player in the console */
    chtype   m_symbol;
    /** number representing the color of character in the console */
    int    m_color;

};