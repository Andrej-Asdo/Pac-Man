#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include "Game.hpp"

using namespace std;

Game::Game(std::string filePath)
: m_filePath(filePath),
  m_map(),
  m_players(),
  m_width(),
  m_height(),
  m_loadFile(),
  m_dotsNumber(),
  m_isEatableMode(false),
  m_eatTime(),
  m_dotsBonus(DOTSBONUS),
  m_startCycle(STARTCYCLE)
{}

Game::~Game()
{
    // Delete map
    for(auto row = m_map.begin(); row != m_map.end(); ++row)
    {
        for(auto item = row->begin(); item != row->end(); ++item)
        {
            delete *item;
        }
    }

    // Delete characters
    for(auto character = m_players.begin(); character != m_players.end(); ++character)
    {
        delete *character;
    }
}

void Game::load()
{
    m_loadFile.open(m_filePath);
    if(m_loadFile.fail())
        throw std::logic_error("Load file does not exist or is corrupted!");
}

void Game::loadPlayers()
{
    string line;
    int x, y;
    int ghostNumber;
    getline(m_loadFile, line);
    istringstream lineStream;
    lineStream.str(line);
    lineStream >> ghostNumber;
    for(int i=0; i < ghostNumber+1; i++)
    {
        getline(m_loadFile, line);
        if(line == "\n" || m_loadFile.eof())
            break;
        istringstream lineStream;
        lineStream.str(line);
        lineStream >> x >> y;
        /* Check if coordinates are 2 and valid */
        if(x == 0 || y == 0)
            throw std::invalid_argument("Coordinates invalid!");
        /* Add players */
        switch(i)
        {
            case 0:
                m_players.push_back( new Player(x, y) );
                break;
            case 1:
                m_players.push_back( new GhostEasy(x,y) );
                break;
            case 2:
                m_players.push_back( new GhostMedium(x,y) );
                break;
            case 3:
                m_players.push_back( new GhostAdvanced(x,y) );
                break;
            case 4:
                m_players.push_back( new GhostHard(x,y) );
                break;
            
        }
    }
}

void Game::loadMap()
{
    string line;
    size_t width, height;
    getline(m_loadFile, line);
    istringstream lineStream;
    lineStream.str(line);
    lineStream >> width >> height;
    m_map.reserve(height);
    m_height = height;
    m_width  = width;
    for(size_t y=0; y < height; y++)
    {
        m_map.push_back(vector<CTile *>());
        getline(m_loadFile, line);
        /* Check if the map is regular */
        if(line.size() != width )
            throw std::invalid_argument("Map invalid! Dimensions are not the same");
        for(size_t x=0; x < width; x++)
        {
            /* Check if map has borders */
            if(y == 0 || y == height - 1)
                if(line[x] != 'x')
                    throw std::invalid_argument("Map invalid! Borders are not closed!");
            if(x == 0 || x == width - 1)
                if(line[x] != 'x')
                    throw std::invalid_argument("Map invaalid! Borders are not closed!");
            switch(line[x])
            {
                /* Border */
                case 'x':
                    m_map[y].push_back( new CTile( x,y, ACS_BLOCK | COLOR_PAIR(BLOCK_PAIR) ) );
                    break;
                /* Dots */
                case '.':
                    m_map[y].push_back( new CTile( x,y, ACS_BULLET ) );
                    ++m_dotsNumber;
                    break;
                /* Doors */
                case 'E':
                    m_map[y].push_back( new CTile( x,y, ACS_DARROW ) );
                    Ghost::spawnPoint = Coords(x,y-1);
                    break;
                /* Bonus */
                case 'B':
                    m_map[y].push_back( new CTile( x,y, '*' | WA_BOLD | COLOR_PAIR(BONUS_PAIR) ) );
                    break;
                /* Energizer */
                case 'G':
                    m_map[y].push_back( new CTile( x,y, ACS_DIAMOND | COLOR_PAIR(ENERGIZER_PAIR) ) );
                    break;
                /* Teleport */
                case 'T':
                    m_map[y].push_back( new CTile( x,y, ' ' | COLOR_PAIR(TELEPORT_PAIR) ) );
                    break;
                /* Blank space */
                case ' ':
                    m_map[y].push_back( new CTile( x,y, ' ' ) );
                    break;
            }
        }
    }
}

void Game::loadOptional()
{
    int position = 0;
    size_t startCycle = 0;
    auto pacman = ((Player *)(*(m_players.begin())));
    while(! m_loadFile.eof())
    {
        string line;
        size_t loaded;
        getline(m_loadFile, line);
        istringstream lineStream;
        lineStream.str(line);
        lineStream >> loaded;
        /* Optional data probably corrupted */
        if(line.size() < 1 || loaded > 3000)
            break;
        switch(position)
        {
            case 0:
                pacman->setBonusPoints(loaded);
                break;
            case 1:
                pacman->setLives(loaded);
                break;
            case 2:
                startCycle = loaded;
                break;
        }
        position++;
    }
    /* StartCycle not provided -> use default */
    if(startCycle == 0)
        startCycle = m_startCycle;
    else
        m_startCycle = startCycle;
    int multiplier = 1;
    /* Apply StartCycle for every ghost */
    for(auto ghost = ++(m_players.begin()); ghost != m_players.end(); ghost++)
    {
        dynamic_cast<Ghost *>(*ghost)->setStartCycle( multiplier * startCycle );
        ++multiplier;
    }
}

void Game::renderMap()
{
    load();
    loadPlayers();
    loadMap();
    loadOptional();

    /* Check possible abnormalities in coordinates of players */
    for(auto player = m_players.begin(); player != m_players.end(); player++)
    {
        Coords coords = (*player)->getBeginCoords();
        if(coords.x < 1 || coords.x > m_width - 2 || coords.y < 1 || coords.y > m_height - 2 )
            throw std::invalid_argument("Invalid coordinates given!");
        chtype block = (ACS_BLOCK | COLOR_PAIR(BLOCK_PAIR));
        if(m_map[coords.y][coords.x]->getType() == block)
            throw std::invalid_argument("Player spawned on a border!");
    }
    if(Ghost::spawnPoint == Coords(0,0))
        throw std::invalid_argument("Doors not provided!");
}

void Game::startGame(Board & board)
{
    for(size_t y = 0; y < m_map.size(); y++)
    {
        for(size_t x = 0; x < m_map[y].size(); x++)
        {
            board.addChar(y, x, m_map[y][x]->getType());
        }
    }
    for(auto player = m_players.begin(); player != m_players.end(); ++player)
    {
        (*player)->spawn(board);

    }
    board.writeLives(((Player *)(* m_players.begin()))->getLives());
    board.writePoints(((Player *)(* m_players.begin()))->getAllPoints());
    board.refresh();
}

int Game::getHeigth()
{
    return m_height;
}

int Game::getWidth()
{
    return m_width;
}

void Game::update(Board & board)
{
    /* Check if there is an eatable mode enabled and if time is over */
    if(m_isEatableMode)
    {
        if( std::time(nullptr) - m_eatTime > 10 )
        {
            for(auto ghost = ++(m_players.begin()); ghost != m_players.end(); ++ghost)
            {
                dynamic_cast<Ghost *>(*ghost)->endEatable();
            }
        }
    }
    for(auto player = m_players.begin(); player != m_players.end(); ++player)
    {
        if(player != m_players.begin())
        {
            auto pacman = ((Player *)(*(m_players.begin())));
            /* Check whether player was caught */
            if( pacman->collision(*player))
            {
                if( dynamic_cast<Ghost *>(*player)->isEatable() )
                {
                    (*player)->spawn(board);
                    dynamic_cast<Ghost *>(*player)->endEatable();
                    pacman->addBonus();
                    board.writePoints(pacman->getAllPoints());
                }
                else
                {
                    pacman->looseLife();
                    for(auto player = m_players.begin(); player != m_players.end(); ++player)
                    {
                        Coords previous = (*player)->getCoords();
                        board.removeChar(previous.y, previous.x);
                        (*player)->spawn(board);
                    }
                    board.writeLives(pacman->getLives());
                }
                return;
            }
        }
        Coords previous = (*player)->getCoords();
        board.removeChar(previous.y, previous.x);
        /* Check for free directions */
        int freeDirections[4] = {0};
        if(checkWall(previous, CPLAYER_RIGHT))
            freeDirections[0] = 1;
        if(checkWall(previous, CPLAYER_UP))
            freeDirections[1] = 1;
        if(checkWall(previous, CPLAYER_LEFT))
            freeDirections[2] = 1;
        if(checkWall(previous, CPLAYER_DOWN))
            freeDirections[3] = 1;
        MoveInfo moveInfo(m_players[0]->getCoords(), freeDirections, m_map);
        /* Let player move */
        (*player)->move( moveInfo );
        Coords current = (*player)->getCoords();
        /* The CPlayer moved */
        if(current != previous)
        {
            if(player == m_players.begin())
            {
                if( m_map[current.y][current.x]->getType() == ACS_BULLET )
                {
                    m_map[current.y][current.x]->setType(' ');
                    ((Player *)(* player))->addPoint();
                    board.writePoints(((Player *)(* player))->getAllPoints());
                }
                else if( m_map[current.y][current.x]->getType() == ('*' | WA_BOLD | COLOR_PAIR(BONUS_PAIR)) )
                {
                    m_map[current.y][current.x]->setType(' ');
                    ((Player *)(* player))->addBonus();
                    board.writePoints(((Player *)(* player))->getAllPoints());
                }
                else if( m_map[current.y][current.x]->getType() == (ACS_DIAMOND | COLOR_PAIR(ENERGIZER_PAIR)) )
                {
                    m_isEatableMode = true;
                    m_eatTime = std::time(nullptr);
                    m_map[current.y][current.x]->setType(' ');
                    for(auto ghost = ++(m_players.begin()); ghost != m_players.end(); ++ghost)
                    {
                        dynamic_cast<Ghost *>(*ghost)->makeEatable();
                    }
                }
                else if( m_map[current.y][current.x]->getType() ==  (' ' | COLOR_PAIR(TELEPORT_PAIR)) )
                {
                    ((Player *)(* player))->teleport(m_width);
                }
            }
            else
            {
                board.addChar(previous.y, previous.x, m_map[previous.y][previous.x]->getType());
                auto pacman = ((Player *)(*(m_players.begin())));
                /* Check whether player was caught */
                if( pacman->collision(*player))
                {
                    if( dynamic_cast<Ghost *>(*player)->isEatable() )
                    {
                        (*player)->spawn(board);
                        dynamic_cast<Ghost *>(*player)->endEatable();
                        pacman->addBonus();
                        board.writePoints(pacman->getAllPoints());
                    }
                    else
                    {
                        pacman->looseLife();
                        for(auto player = m_players.begin(); player != m_players.end(); ++player)
                        {
                            Coords previous = (*player)->getCoords();
                            board.removeChar(previous.y, previous.x);
                            (*player)->spawn(board);
                        }
                        board.writeLives(pacman->getLives());
                    }
                    return;
                }
            }
        }
    }
    auto pacman = ((Player *)(*(m_players.begin())));
    /* Check if another bonus can be placed */
    if(pacman->getPoints() % m_dotsBonus == 0)
    {
        Coords tempCoords = pacman->getBeginCoords();
        if( m_map[tempCoords.y][tempCoords.x]->getType() == ' ' )
        {
            m_map[tempCoords.y][tempCoords.x]->setType('*' | WA_BOLD | COLOR_PAIR(BONUS_PAIR));
            board.addChar(tempCoords.y, tempCoords.x, ('*' | WA_BOLD | COLOR_PAIR(BONUS_PAIR)));
        }
    }
}

void Game::redraw(Board & board)
{
    for(auto player = m_players.begin(); player != m_players.end(); ++player)
    {
        (*player)->print(board);
    }
}

bool Game::gameOver()
{
    if(((Player *)m_players[0])->getPoints() == m_dotsNumber)
    {
        return true;
    }
    else if(((Player *)m_players[0])->getLives() == 0)
    {
        return true;
    }
    else
    {
        return false;
    }
}

int Game::processInput(chtype input, Board & board)
{
    Coords tempCoords = ((Player *)m_players[0])->getCoords();
    switch(input)
    {
        case KEY_UP:
        case 'w':
            if( checkWall(tempCoords, CPLAYER_UP) )
                ((Player *)m_players[0])->changeDirection(CPLAYER_UP);
            break;
        case KEY_LEFT:
        case 'a':
            if( checkWall(tempCoords, CPLAYER_LEFT))
                ((Player *)m_players[0])->changeDirection(CPLAYER_LEFT);
            break;
        case KEY_DOWN:
        case 's':
            if( checkWall(tempCoords, CPLAYER_DOWN))
                ((Player *)m_players[0])->changeDirection(CPLAYER_DOWN);
            break;
        case KEY_RIGHT:
        case 'd':
            if( checkWall(tempCoords, CPLAYER_RIGHT))
            ((Player *)m_players[0])->changeDirection(CPLAYER_RIGHT);
            break;
        case 'p':
        case 'P':
            int choice = board.showPauseMenu();
            board.hidePauseMenu();
            if( choice == 2 )
                return 2;
            else if( choice == 1 )
                saveGame();
    }
    return 1;
}

bool Game::checkWall(const Coords & p_coords, int direction)
{
    chtype block = ACS_BLOCK | COLOR_PAIR(BLOCK_PAIR);
    chtype door = ACS_DARROW;
    switch(direction)
    {
        case CPLAYER_UP:
            if( m_map[p_coords.y - 1 ][p_coords.x]->getType() == block || m_map[p_coords.y - 1 ][p_coords.x]->getType() == door )
                return false;
            else
                return true;
            break;
        case CPLAYER_DOWN:
            if( m_map[p_coords.y + 1 ][p_coords.x]->getType() == block || m_map[p_coords.y + 1 ][p_coords.x]->getType() == door )
                return false;
            else
                return true;
            break;
        case CPLAYER_LEFT:
            if( m_map[p_coords.y][p_coords.x - 1 ]->getType() == block || m_map[p_coords.y][p_coords.x - 1 ]->getType() == door )
                return false;
            else
                return true;
            break;
        case CPLAYER_RIGHT:
            if( m_map[p_coords.y][p_coords.x + 1 ]->getType() == block || m_map[p_coords.y][p_coords.x + 1 ]->getType() == door )
                return false;
            else
                return true;
            break;
    }
    return false;
}

void Game::saveGame()
{
    /* Get the name of saved file by time */ 
    std::time_t result = std::time(nullptr);
    std::tm tm = *std::localtime(&result);
    std::stringstream time;
    time << std::put_time(&tm, "%a-%F-%T");
    std::string path = "./examples/Save-";
    path.append(time.str());
    std::ofstream outputFile; 
    try
    {
        outputFile.open(path, std::ofstream::out);  
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    /* Store the number of ghosts */
    int numberGhosts = m_players.size() - 1;
    outputFile << numberGhosts << endl;

    /* Store the beginning coordinates of the players */
    for( auto player = m_players.begin(); player != m_players.end(); ++player)
    {
        Coords coords = (*player)->getBeginCoords();
        outputFile << coords.x << " " << coords.y << endl;
    }

    /* Save the dimensions of the map*/
    outputFile << m_width << ' ' << m_height << endl;

    /* Save the map */
    for( auto row = m_map.begin(); row != m_map.end(); ++row )
    {
        for(auto tile = row->begin(); tile != row->end(); ++tile)
        {
            chtype tileType = (*tile)->getType();
            /* Border */
            if( tileType == (ACS_BLOCK | COLOR_PAIR(BLOCK_PAIR)) )
                outputFile << 'x';
            /* Dots */
            else if( tileType ==  (ACS_BULLET) )
                outputFile << '.';
            /* Doors */
            else if( tileType ==  (ACS_DARROW) )
                outputFile << 'E';
            /* Bonus */
            else if( tileType ==  ('*' | WA_BOLD | COLOR_PAIR(BONUS_PAIR)) )
                outputFile << 'B';
            /* Energizer */
            else if( tileType ==  (ACS_DIAMOND | COLOR_PAIR(ENERGIZER_PAIR)) )
                outputFile << 'G';
            /* Teleport */
            else if( tileType == (' ' | COLOR_PAIR(TELEPORT_PAIR)) )
                outputFile << 'T';
            /* Blank space */
            else
                outputFile << ' ';
        }
        outputFile << endl;
    }

    /* Save points, lives and startCycle */
    auto pacman = ((Player *)(*(m_players.begin())));
    outputFile << pacman->getAllPoints() << endl;
    outputFile << pacman->getLives() << endl;
    outputFile << m_startCycle;

    /* Close the saved file */
    outputFile.close();
}

std::pair<int,std::string> Game::getEnd()
{
    auto pacman = (Player *)(*m_players.begin());
    size_t points = pacman->getAllPoints();
    std::string notice;
    if( pacman->getLives() == 0 )
        notice = "You LOST!";
    else
        notice = "You WON!";
    return std::pair<int, std::string>(points, notice);
}