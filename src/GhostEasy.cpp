#include "GhostEasy.hpp"

GhostEasy::GhostEasy(int x, int y)
: CPlayer(x,y, '@', COLOR_PAIR(EASYG_PAIR)),
  Ghost()
{}

GhostEasy::~GhostEasy() {}

void GhostEasy::move(MoveInfo & moveInfo)
{
    if(m_spawnCount < m_startCycle)
    {
        m_spawnCount++;
        return;
    }
    if(m_eatable)
    {
        /* Move every 2 cycles */
        m_cycleCount++;
        if(m_cycleCount % 2 != 0)
            return;
        m_cycleCount = 0;
    }
    if( m_startCycle == m_spawnCount && m_coords == m_beginCoords)
    {
        m_coords = Ghost::spawnPoint;
        m_direction = CPLAYER_RIGHT;
        return;
    }
    if(moveInfo.numberOfFree > 2 || moveInfo.freeDirections[ m_direction - 1 ] != 1)
        calculateMove(moveInfo);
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

void GhostEasy::calculateMove(MoveInfo & moveInfo)
{
    int direction = rand() % 4;
    if( moveInfo.freeDirections[0] == 1 && direction == 0 )
        m_direction = CPLAYER_RIGHT;
    else if( moveInfo.freeDirections[1] == 1 && direction == 1 )
        m_direction = CPLAYER_UP;
    else if( moveInfo.freeDirections[2] == 1 && direction == 2 )
        m_direction = CPLAYER_LEFT;
    else if( moveInfo.freeDirections[3] == 1 && direction == 3 )
        m_direction = CPLAYER_DOWN;

}