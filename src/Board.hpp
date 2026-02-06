#pragma once
#include <ncurses.h>
#include <string>

#define BLOCK_PAIR      1
#define ENERGIZER_PAIR  2
#define BONUS_PAIR      3
#define PLAYER_PAIR     4
#define EASYG_PAIR      5
#define MEDIUMG_PAIR    6
#define ADVANCEDG_PAIR  7
#define HARDG_PAIR      8
#define EATABLE_PAIR    9
#define TELEPORT_PAIR   10

/** A class that takes care of showing menus and the game */
class Board
{
public:
    /**
     * @brief Construct a new Board object.
     * 
     * @param height the height of map
     * @param width  the width of map
     */
    Board(int height, int width);
    /**
     * @brief Destroy the Board object.
     * 
     */
    ~Board();
    /**
     * @brief Add one char to the map on given position.
     * 
     * @param y     coordinate y
     * @param x     coordinate x
     * @param ch    character
     */
    void addChar(int y, int x, chtype ch);
    /**
     * @brief Delete a character on given position.
     * 
     * @param y     coordinate y
     * @param x     coordinate x
     */
    void removeChar(int y, int x);
    /**
     * @brief Refresh the terminal.
     * 
     */
    void refresh();
    /**
     * @brief Get the input from keyboard.
     * 
     * @return chtype the key pressed
     */
    chtype getInput();
    /**
     * @brief Set the time to wait for user to press a key.
     * 
     * @param timeout the time in ms
     */
    void setTimeout(int timeout);
    /**
     * @brief Write the PacMan's points on the terminal.
     * 
     * @param points the PacMan's points
     */
    void writePoints(size_t points);
    /**
     * @brief Write the PacMan's lives on the terminal.
     * 
     * @param lives the PacMan's lives
     */
    void writeLives(size_t lives);
    /**
     * @brief Show pause menu on the screen.
     * 
     * @return int choice that player made in the menu.
     */
    int showPauseMenu();
    /**
     * @brief Hide and delete the menu from screen.
     * 
     */
    void hidePauseMenu();
    /**
     * @brief Show screen with points at the end of the game.
     * 
     * @param endNotice the notice to show (win/loss)
     * @param points    number of points achieved in total
     */
    void showEndScreen(std::string endNotice, size_t points);
private:
    /** main window */
    WINDOW * m_window;
    /** window with the points and lives */
    WINDOW * m_pointsWin;
    /** pause menu window */
    WINDOW * m_pauseMenu;
    /** height and width of the main map */
    int      m_height, m_width;
    /**
     * @brief Construct the main map.
     * 
     * @param height the height of the map
     * @param width  the width of the map
     */
    void construct(int height, int width);
};
