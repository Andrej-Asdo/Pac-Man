#include "GhostAdvanced.hpp"

GhostAdvanced::GhostAdvanced(int x, int y)
: CPlayer(x, y, '@', COLOR_PAIR(ADVANCEDG_PAIR)),
  Ghost()
{}

GhostAdvanced::~GhostAdvanced() {}

void GhostAdvanced::move(MoveInfo & moveInfo)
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
    bool moved = false;
    /* Move in primary direction */
    switch(m_direction)
    {
        case CPLAYER_UP:
            if(moveInfo.freeDirections[1])
            {
                m_coords.y--;
                moved = true;
            }
            break;
        case CPLAYER_DOWN:
            if(moveInfo.freeDirections[3])
            {
                m_coords.y++;
                moved = true;
            }
            break;
        case CPLAYER_LEFT:
            if(moveInfo.freeDirections[2])
            {
                m_coords.x--;
                moved = true;
            }
            break;
        case CPLAYER_RIGHT:
            if(moveInfo.freeDirections[0])
            {
                m_coords.x++;
                moved = true;
            }
            break;
    }
    /* If successful move -> end */
    if(moved == true)
        return;
    /* Move in primary direction not successful, try secondary */
    switch(m_anotherDirection)
    {
        case CPLAYER_UP:
            if(moveInfo.freeDirections[1])
            {
                m_coords.y--;
               
            }
            break;
        case CPLAYER_DOWN:
            if(moveInfo.freeDirections[3])
            {
                m_coords.y++;
                moved = true;
            }
            break;
        case CPLAYER_LEFT:
            if(moveInfo.freeDirections[2])
            {
                m_coords.x--;
                moved = true;
            }
            break;
        case CPLAYER_RIGHT:
            if(moveInfo.freeDirections[0])
            {
                m_coords.x++;
                moved = true;
            }
            break;
    }
}

void GhostAdvanced::calculateMove(MoveInfo & moveInfo)
{
    double adjacent = moveInfo.playerCoords.x - m_coords.x;
    double opposite = -1 * (moveInfo.playerCoords.y - m_coords.y);
    if( adjacent == 0 && opposite < 0 )
    {
        m_direction = CPLAYER_DOWN;
        m_anotherDirection = CPLAYER_LEFT;
        return;
    }
    else if ( adjacent == 0 && opposite > 0 )
    {
        m_direction = CPLAYER_UP;
        m_anotherDirection = CPLAYER_RIGHT;
        return;
    }
    double angle = atan(opposite / adjacent) * 180 / 3.1415;
    if( angle >= -45 && angle < 45 && moveInfo.freeDirections[0] == 1 && adjacent > 0 )
    {
        m_direction = CPLAYER_RIGHT;
        m_anotherDirection = CPLAYER_DOWN;
    }
    else if( angle >= 45 && angle < 90 && moveInfo.freeDirections[1] == 1 && adjacent > 0)
    {
        m_direction = CPLAYER_UP;
        m_anotherDirection = CPLAYER_RIGHT;
    }
    else if( angle >= -45 && angle < 45 && moveInfo.freeDirections[2] == 1 && adjacent < 0 )
    {
        m_direction = CPLAYER_LEFT;
        m_anotherDirection = CPLAYER_UP;
    }
    else if( angle >= 45 && angle < 90 && moveInfo.freeDirections[3] == 1 && adjacent < 0)
    {
        m_direction = CPLAYER_DOWN;
        m_anotherDirection = CPLAYER_LEFT;
    }   
}