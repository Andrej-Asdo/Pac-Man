#include "CTile.hpp"

CTile::CTile(int x, int y, chtype symbol)
: m_coords(Coords(x,y) ),
  m_type(symbol)
{}

CTile::~CTile() {}

chtype CTile::getType()
{
    return m_type;
}

void CTile::setType(chtype type)
{
    m_type = type;
}