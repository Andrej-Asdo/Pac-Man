#pragma once

#include <ncurses.h>
#include <string>
#include <vector>
#include <iostream>
#include <fstream>
#include <ctime>
#include <iomanip>
#include "CPlayer.hpp"
#include "Player.hpp"
#include "GhostEasy.hpp"
#include "GhostMedium.hpp"
#include "GhostAdvanced.hpp"
#include "GhostHard.hpp"
#include "CTile.hpp"
#include "Board.hpp"
#include "MoveInfo.hpp"


static const size_t DOTSBONUS = 30;
static const size_t STARTCYCLE = 5;

/** A class to represent the control of the game */
class Game
{
public:
    /**
     * @brief Construct a new Game object.
     * 
     * @param filePath a path to the saved game
     */
    Game(std::string filePath);
    /**
     * @brief Destroy the Game object.
     * 
     */
    ~Game();
    /**
     * @brief Render a map from file.
     * 
     */
    void renderMap();
    /**
     * @brief Start the game cycle.
     * 
     * @param board the board to write into.
     */
    void startGame(Board & board);
    /**
     * @brief Check whether game is over.
     * 
     * @return true  if game is over
     * @return false otherwise
     */
    bool gameOver();
    /**
     * @brief Update the game (in cycle).
     * 
     * @param board the board to write into.
     */
    void update(Board & board);
    /**
     * @brief Process the input from user.
     * 
     * @param input the key pressed
     * @param board the board to write into
     * @return int  1 if game continues and 2 if game ends
     */
    int processInput(chtype input, Board & board);
    /**
     * @brief Redraw positions of the PacMan and ghosts.
     * 
     * @param board the board to write into
     */
    void redraw(Board & board);
    /**
     * @brief Get the Heigth of the map.
     * 
     * @return int the height
     */
    int getHeigth();
    /**
     * @brief Get the Width of the map
     * 
     * @return int the width
     */
    int getWidth();
    /**
     * @brief Provide ending process with info needed such as points and status.
     * 
     * @return std::pair<int,std::string> the info provided
     */
    std::pair<int,std::string> getEnd();
private:
    /** a path to the saved game */
    std::string m_filePath;
    /** a vector of created tiles in the console (map) */
    std::vector< std::vector<CTile *> > m_map;
    /** a vector of characters in the game */
    std::vector< CPlayer *> m_players;
    /** the width and height of the map */
    int m_width, m_height;
    /** the input stream of file */
    std::ifstream m_loadFile;
    /** the total number of dots in the map */
    size_t m_dotsNumber;
    /** store info whether the Eatable mode is switched on */
    bool m_isEatableMode;
    /** the time during which Eatable mode is active */
    std::time_t m_eatTime;
    /** the number of dots the PacMan must eat before getting a bonus */
    size_t m_dotsBonus;
    /** The lowest start cycle of all ghosts (at spawning) */
    size_t m_startCycle;

    /**
     * @brief Load the file provided.
     * 
     */
    void load();
    /**
     * @brief Load the players.
     * 
     */
    void loadPlayers();
    /**
     * @brief Load the tiles from the file.
     * 
     */
    void loadMap();
    /**
     * @brief Load optional parameters from the file. 
     * 
     */
    void loadOptional();
    /**
     * @brief Check whether there is a wall in the given direction. 
     * 
     * @param p_coords   coordinates of the CPlayer
     * @param direction  direction of the CPlayer
     * @return true      it is possible to make move there
     * @return false     otherwise
     */
    bool checkWall(const Coords & p_coords, int direction);
    /**
     * @brief Save the game and current progress to the file.
     * 
     */
    void saveGame();
};
