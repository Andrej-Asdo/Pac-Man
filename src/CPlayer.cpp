#include "CPlayer.hpp"

CPlayer::CPlayer(int x, int y, chtype symbol, int color)
: m_beginCoords(Coords(x,y)),
  m_coords(m_beginCoords),
  m_direction(0),
  m_symbol(symbol),
  m_color(color)
{}

CPlayer::~CPlayer() {}

bool CPlayer::collision(CPlayer * other) const
{
    if(this->m_coords == other->m_coords)
        return true;
    else
        return false;
}

const Coords & CPlayer::getCoords() const
{
    return m_coords;
}

const chtype & CPlayer::getSymbol() const
{
    return m_symbol;
}

const Coords & CPlayer::getBeginCoords() const
{
    return m_beginCoords;
}

void CPlayer::spawn(Board & board)
{
    board.addChar(m_beginCoords.y, m_beginCoords.x, m_symbol | m_color);
    m_coords = m_beginCoords;
}

void CPlayer::print(Board & board)
{
    board.addChar(m_coords.y, m_coords.x, m_symbol | m_color);
}