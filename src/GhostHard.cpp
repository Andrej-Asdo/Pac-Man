#include "GhostHard.hpp"

GhostHard::GhostHard(int x, int y)
: CPlayer(x,y, '@', COLOR_PAIR(HARDG_PAIR)),
  Ghost()
{}

GhostHard::~GhostHard() {}

void GhostHard::move(MoveInfo & moveInfo)
{
    if(m_spawnCount < m_startCycle)
    {
        m_spawnCount++;
        return;
    }
    if(m_eatable)
    {
        /* Move every 3 cycles */
        m_cycleCount++;
        if(m_cycleCount % 3 != 0)
            return;
        m_cycleCount = 0;
    }
    if( m_startCycle == m_spawnCount && m_coords == m_beginCoords)
    {
        m_coords = Ghost::spawnPoint;
        m_direction = CPLAYER_RIGHT;
        return;
    }
    else if(moveInfo.numberOfFree > 2 || moveInfo.freeDirections[ m_direction - 1 ] != 1)
    {
        if(m_eatable)
            scaredMove(moveInfo);
        else
            calculateMove(moveInfo);
    }
    switch(m_direction)
    {
        case CPLAYER_UP:
            if(moveInfo.freeDirections[1])
                m_coords.y--;
            break;
        case CPLAYER_DOWN:
            if(moveInfo.freeDirections[3])
                m_coords.y++;
            break;
        case CPLAYER_LEFT:
            if(moveInfo.freeDirections[2])
                m_coords.x--;
            break;
        case CPLAYER_RIGHT:
            if(moveInfo.freeDirections[0])
                m_coords.x++;
            break;
    }   
}

void GhostHard::calculateMove(MoveInfo & moveInfo)
{
    /* The resulting path */
    std::map< std::pair<int, int> , std::pair<int, int> > predecesors;

    /* the destination -> PacMan's coords */
    std::pair<int, int> destination (moveInfo.playerCoords.y, moveInfo.playerCoords.x);

    if( !findByBFS(moveInfo, predecesors) )
    {
        return;
    }
    std::vector< std::pair<int, int> > path;
    std::pair<int, int> crawl = destination;
    path.push_back(crawl);
    while( predecesors.count(crawl) == 1 )
    {
        path.push_back(predecesors[crawl]);
        crawl = predecesors[crawl];
    }
    int distX = m_coords.x - (path[path.size()-2]).second;
    int distY = m_coords.y - (path[path.size()-2]).first;
    if( distX == -1 && distY == 0 )
        m_direction = CPLAYER_RIGHT;
    else if ( distX == 0 && distY == 1 )
        m_direction = CPLAYER_UP;
    else if ( distX == 1 && distY == 0 )
        m_direction = CPLAYER_LEFT;
    else if ( distX == 0 && distY == -1 )
        m_direction = CPLAYER_DOWN;
}

bool GhostHard::findByBFS(MoveInfo & moveInfo, std::map< std::pair<int, int> , std::pair<int, int> > & predecesors)
{
    /* Starting point -> Ghost's coords */
    std::pair<int, int> start (m_coords.y, m_coords.x);

    /* the destination -> PacMan's coords */
    std::pair<int, int> destination (moveInfo.playerCoords.y, moveInfo.playerCoords.x);
    
    /* The set of visited nodes */
    std::set< std::pair<int, int> > visited;

    /* The queue of to be visited nodes */
    std::queue< std::pair<int, int> > queue;

    chtype block = ACS_BLOCK | COLOR_PAIR(BLOCK_PAIR);
    visited.insert(start);
    queue.push(start);
    std::pair<int, int> neighbour;
    while( ! queue.empty() )
    {
        /* Remove the node and process its neighbours */
        std::pair<int, int> node = queue.front();
        queue.pop();

        /* Process all the neighbours */
        if ( moveInfo.map[ node.first ][ node.second + 1 ]->getType() != block )
        {
            neighbour = std::pair<int, int>(node.first, node.second + 1);
            if(visited.count(neighbour) == 0)
            {
                queue.push(neighbour);
                visited.insert(neighbour);
                predecesors[neighbour] = node;
                if(neighbour == destination)
                    return true;
            }
        }
        if ( moveInfo.map[ node.first ][ node.second - 1 ]->getType() != block )
        {
            neighbour = std::pair<int, int>(node.first, node.second - 1);
            if(visited.count(neighbour) == 0)
            {
                queue.push(neighbour);
                visited.insert(neighbour);
                predecesors[neighbour] = node;
                if(neighbour == destination)
                    return true;
            }
        }
        if ( moveInfo.map[ node.first + 1 ][ node.second ]->getType() != block )
        {
            neighbour = std::pair<int, int>(node.first + 1, node.second);
            if(visited.count(neighbour) == 0)
            {
                queue.push(neighbour);
                visited.insert(neighbour);
                predecesors[neighbour] = node;
                if(neighbour == destination)
                    return true;
            }
        }
        if ( moveInfo.map[ node.first - 1 ][ node.second ]->getType() != block )
        {
            neighbour = std::pair<int, int>(node.first - 1, node.second);
            if(visited.count(neighbour) == 0)
            {
                queue.push(neighbour);
                visited.insert(neighbour);
                predecesors[neighbour] = node;
                if(neighbour == destination)
                    return true;
            }
        }
    }
    return false;
}