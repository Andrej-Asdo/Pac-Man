#include "Player.hpp"

Player::Player(int x, int y, size_t points)
: CPlayer(x, y, 'Q', COLOR_PAIR(PLAYER_PAIR)),
  m_points(points),
  m_lives(LIVES)
{}

Player::~Player() {}

void Player::move(MoveInfo & moveInfo)
{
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

void Player::changeDirection(const int direction)
{
    m_direction = direction;
}

size_t Player::getLives()
{
    return m_lives;
}

size_t Player::getPoints()
{
    return m_points;
}

void Player::addPoint()
{
    m_points++;
}

void Player::looseLife()
{
    --m_lives;
}

void Player::addBonus()
{
    m_bonuses += 50;
}

size_t Player::getAllPoints()
{
    return m_points + m_bonuses;
}

void Player::teleport(int width)
{
    if(m_coords.x < width/2)
        m_coords.x = width - 3;
    else
        m_coords.x = 2;
}

void Player::setLives(size_t lives)
{
    m_lives = lives;
}

void Player::setBonusPoints(size_t points)
{
    m_bonuses = points;
}