#include "Board.hpp"

Board::Board(int height, int width)
: m_height(height),
  m_width(width)
{
    construct(height, width);
}

Board::~Board()
{
    delwin(m_window);
}

void Board::addChar(int y, int x, chtype ch)
{
    mvwaddch(m_window, y, x, ch);
}

void Board::removeChar(int y, int x)
{
    mvwaddch(m_window, y, x, ' ');
}

void Board::refresh()
{
    wrefresh(m_window);
}

chtype Board::getInput()
{
    return wgetch(m_window);
}

void Board::writePoints(size_t points)
{
    mvwaddstr(m_pointsWin, 0,9, std::to_string(points).c_str());
    wrefresh(m_pointsWin);
}

void Board::writeLives(size_t lives)
{
    mvwaddstr(m_pointsWin, 1,9, std::to_string(lives).c_str());
    wrefresh(m_pointsWin);
}

void Board::construct(int height, int width)
{
    int xMax, yMax;
    initscr();
    curs_set(0);
    getmaxyx(stdscr, yMax, xMax);
    m_window = newwin(height, width, (yMax / 2) - (height / 2), (xMax / 2) - (width / 2) );
    box(m_window,0,0); // create border
    /* Initialise color pairs */
    init_pair(BLOCK_PAIR, COLOR_YELLOW, 0);
    init_pair(ENERGIZER_PAIR, COLOR_CYAN, 0);
    init_pair(BONUS_PAIR, COLOR_CYAN, 0);
    init_pair(PLAYER_PAIR, COLOR_MAGENTA, 0);
    init_pair(EASYG_PAIR, COLOR_GREEN, 0);
    init_pair(MEDIUMG_PAIR, COLOR_MAGENTA, 0);
    init_pair(ADVANCEDG_PAIR, COLOR_BLUE, 0);
    init_pair(HARDG_PAIR, COLOR_RED, 0);
    init_pair(EATABLE_PAIR, COLOR_WHITE, 0);
    init_pair(TELEPORT_PAIR, 0, COLOR_GREEN);
    /* Allow keypad input */
    keypad(m_window, true);
    /* Don't print out the input */
    noecho();

    m_pointsWin = newwin(3, width, (yMax / 2) - (height / 2) + height, (xMax / 2) - (width / 2));
    mvwaddstr(m_pointsWin, 0,0, "Points: ");
    mvwaddstr(m_pointsWin, 1,0, "Lives: ");
    mvwaddstr(m_pointsWin, 2,0, "Press P to pause and show menu.");
}

void Board::setTimeout(int timeout)
{
    wtimeout(m_window, timeout);
}

int Board::showPauseMenu()
{
    int xMax, yMax;
    getmaxyx(stdscr, yMax, xMax);
    WINDOW * m_pauseMenu = newwin(10, m_width/2, (yMax / 2) - (m_height / 4), (xMax / 2) - (m_width / 4) );
    wattron(m_pauseMenu, A_BOLD);
    mvwaddstr(m_pauseMenu, 1,m_width/6, "PAUSED");
    wattroff(m_pauseMenu, A_BOLD);
    box(m_pauseMenu,0,0);
    keypad(m_pauseMenu, true);
    wrefresh(m_pauseMenu);
    int choice = 0;
    std::string choices [] = {"Continue", "Save", "Quit"};
    while( true )
    {
        for(int i = 0; i < 3; i++)
        {
            if(choice == i)
                wattron(m_pauseMenu, A_STANDOUT);
            mvwaddstr(m_pauseMenu, 4+i,m_width/6, choices[i].c_str());
            wattroff(m_pauseMenu, A_STANDOUT);
        }
        wrefresh(m_pauseMenu);
        chtype chosen = wgetch(m_pauseMenu);
        switch(chosen)
        {
            case KEY_UP:
                --choice;
                if(choice == -1)
                    choice = 0;
                break;
            case KEY_DOWN:
                ++choice;
                if(choice == 3)
                    choice = 2;
                break;
        }
        if(chosen == '\n')
            return choice;
    }
    
}

void Board::hidePauseMenu()
{
    delwin(m_pauseMenu);
    redrawwin(m_window);
    refresh();
}

void Board::showEndScreen(std::string endNotice, size_t points)
{
    std::string pointNotice = "Points: ";
    pointNotice.append( std::to_string(points) );
    int xMax, yMax;
    getmaxyx(stdscr, yMax, xMax);
    WINDOW * endWindow = newwin(10, m_width/2, (yMax / 2) - (m_height / 4), (xMax / 2) - (m_width / 4) );
    /* Show notice */
    wattron(endWindow, A_BOLD);
    mvwaddstr(endWindow, 1,m_width/6, endNotice.c_str());
    wattroff(endWindow, A_BOLD);
    /* Show points */
    wattron(endWindow, A_ITALIC);
    mvwaddstr(endWindow, 3, m_width/6, pointNotice.c_str());
    wattroff(endWindow, A_ITALIC);
    /* Show how to end */
    mvwaddstr(endWindow, 8, m_width/6, "Press ENTER to end.");
    box(endWindow,0,0);
    keypad(endWindow, true);
    wrefresh(endWindow);
    while(true)
    {
        chtype input = wgetch(endWindow);
        if(input == '\n')
            break;
    }
    
    delwin(endWindow);
}