/// \file Player.cpp
/// \brief Code for the game object class Player.

#include "Player.h"
#include "ComponentIncludes.h"

Player::Player(const Vector2& pos) :
    CObject(eSprite::LogoSprite, pos){
    m_fXScale = 0.25;
    m_fYScale = 0.25;

    m_pPlayer = this;
} //constructor

void Player::move() {
    moveDirection = Vector2:: Zero;

    if (m_pKeyboard->Down('W'))
        moveDirection.y += 1.0;
    if (m_pKeyboard->Down('A'))
        moveDirection.x -= 1.0;
    if (m_pKeyboard->Down('S'))
        moveDirection.y -= 1.0;
    if (m_pKeyboard->Down('D'))
        moveDirection.x += 1.0;
       
    moveDirection.Normalize();
    m_vPos += moveDirection * speed * m_pTimer->GetFrameTime();

    for (auto i : segmentList) {
        i->move();
    }
} //move

void Player::addSegment() {
    Segment* b = new Segment(m_vPos);
    segmentList.push_back(b);
}
