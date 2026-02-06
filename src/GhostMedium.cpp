#include "GhostMedium.hpp"

GhostMedium::GhostMedium(int x, int y)
: CPlayer(x, y, '@', COLOR_PAIR(MEDIUMG_PAIR)),
  Ghost()
{}

GhostMedium::~GhostMedium() {}

void GhostMedium::move(MoveInfo & moveInfo)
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

void GhostMedium::calculateMove(MoveInfo & moveInfo)
{
    int wishedDirectionX, wishedDirectionY;
    if( m_coords.x - moveInfo.playerCoords.x > 0)
        wishedDirectionX = CPLAYER_LEFT;
    /* At the same X -> no movement in X direction */
    else if( m_coords.x - moveInfo.playerCoords.x == 0 )
        wishedDirectionX = -1;
    else
        wishedDirectionX = CPLAYER_RIGHT;
    if( m_coords.y - moveInfo.playerCoords.y > 0 )
        wishedDirectionY = CPLAYER_UP;
    /* At the same Y -> no movement in Y direction */
    else if( m_coords.y - moveInfo.playerCoords.y == 0 )
        wishedDirectionY = -1;
    else
        wishedDirectionY = CPLAYER_DOWN;
    
    if( moveInfo.freeDirections[0] == 1 && wishedDirectionX == CPLAYER_RIGHT )
        m_direction = CPLAYER_RIGHT;
    else if( moveInfo.freeDirections[1] == 1 && wishedDirectionY == CPLAYER_UP )
        m_direction = CPLAYER_UP;
    else if( moveInfo.freeDirections[2] == 1 && wishedDirectionX == CPLAYER_LEFT )
        m_direction = CPLAYER_LEFT;
    else if( moveInfo.freeDirections[3] == 1 && wishedDirectionY == CPLAYER_DOWN )
        m_direction = CPLAYER_DOWN;
}