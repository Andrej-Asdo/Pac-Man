#include "Ghost.hpp"

Ghost::Ghost()
: m_eatable(false),
  m_startCycle(10),
  m_eatableColor(COLOR_PAIR(EATABLE_PAIR)),
  m_cycleCount(0),
  m_spawnCount(0)
{}

Ghost::~Ghost()
{}

void Ghost::spawn(Board & board)
{
    CPlayer::spawn(board);
    m_spawnCount = 0;
}

void Ghost::makeEatable()
{
    m_eatable = true;
    switch(m_direction)
    {
        case CPLAYER_RIGHT:
            m_direction = CPLAYER_LEFT;
            break;
        case CPLAYER_LEFT:
            m_direction = CPLAYER_RIGHT;
        case CPLAYER_UP:
            m_direction = CPLAYER_DOWN;
        case CPLAYER_DOWN:
            m_direction = CPLAYER_UP;
    }
    /* Change color */
    if(m_eatableColor == COLOR_PAIR(EATABLE_PAIR))
    {
        int tempColor = m_color;
        m_color = m_eatableColor;
        m_eatableColor = tempColor;
    }
}

void Ghost::endEatable()
{
    m_eatable = false;
    /* Enable previous color again */
    if(m_eatableColor != COLOR_PAIR(EATABLE_PAIR))
    {
        int tempColor = m_color;
        m_color = m_eatableColor;
        m_eatableColor = tempColor;
    }
}

bool Ghost::isEatable()
{
    return m_eatable;
}

void Ghost::scaredMove(MoveInfo & moveInfo)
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

void Ghost::setStartCycle(size_t start)
{
    m_startCycle = start;
}

Coords Ghost::spawnPoint = Coords(0,0);