/// \file Object.cpp
/// \brief Code for the game object class CObject.

#include "Object.h"
#include "ComponentIncludes.h"

CObject::CObject(eSprite t, const Vector2& pos) :
    LBaseObject(t, pos) {
} //constructor


void CObject::draw() {
    m_pRenderer->Draw(this);
}

void CObject::move() {
} //move

void CObject::kill() {
    m_bDead = true;
}

bool CObject::isDead() {
    return m_bDead;
}

void CObject::CollisionResponse(const Vector2& norm, float d, CObject* pObj) {
    if (m_bDead)return; 

    const Vector2 vOverlap = d * norm; 
    const bool bStatic = !pObj || pObj->m_bStatic; 

    if (!m_bStatic && !bStatic) 
        m_vPos += vOverlap / 2; 

    else if (!m_bStatic && bStatic) 
        m_vPos += vOverlap; 
} 
bool CObject::CheckCollision(const CObject& other) const {
    return !(m_vPos.x > other.m_vPos.x + other.m_hitboxSize.x ||
        m_vPos.x + m_hitboxSize.x < other.m_vPos.x ||
        m_vPos.y > other.m_vPos.y + other.m_hitboxSize.y ||
        m_vPos.y + m_hitboxSize.y < other.m_vPos.y);
}


