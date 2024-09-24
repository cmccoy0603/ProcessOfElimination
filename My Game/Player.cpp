/// \file Object.cpp
/// \brief Code for the game object class CObject.

#include "Player.h"
#include "ComponentIncludes.h"

CObject::CObject(eSprite t, const Vector2& pos) :
    LBaseObject(t, pos){
} //constructor

void CObject::move() {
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
} //move

const Vector2& CObject::GetPos() {
    return m_vPos;
} //GetPos

void CObject::kill() {
    m_bDead = true;
} //kill

/// Reader function for the "is dead" flag.
/// \return true if marked as being dead, that is, ready for disposal.

bool CObject::IsDead() {
    return m_bDead;
} //IsDead


