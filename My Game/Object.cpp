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
    onDeath();
}

bool CObject::isDead() {
    return m_bDead;
}

void CObject::onDeath() {
    //Should be overriden by children
}


