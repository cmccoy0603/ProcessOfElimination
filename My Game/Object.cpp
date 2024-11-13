/// \file Object.cpp
/// \brief Code for the game object class CObject.

#include "Object.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"

CObject::CObject(eSprite t, const Vector2& pos) :
    LBaseObject(t, pos) {
    m_vSpriteOffset = Vector2(0.0f);

    bodyDef = b2DefaultBodyDef();
    bodyDef.position = { pos.x, pos.y };
    bodyDef.type = b2_dynamicBody;
    bodyDef.fixedRotation = true;
} //constructor

void CObject::createShape() {
    
}

void CObject::move() {
    //Don't preform any code if you're dead
    if (isDead()) {
        return;
    }

    if (shapeCreated) {
        b2Vec2 b2Pos = b2Body_GetPosition(bodyId);
        m_vPos = { b2Pos.x, b2Pos.y };
        b2Vec2 b2Vel = { m_pVelocity.x, m_pVelocity.y };
        b2Body_SetLinearVelocity(bodyId, b2Vel);
    }
} //move

void CObject::CollisionResponse(CObject* obj) {
    if (m_bDead || obj->isDead()) return; // dead, bail out
}

void CObject::kill() {
    m_bDead = true;
    b2DestroyBody(bodyId);
}


void CObject::onDeath() {
    //Should be overriden by children
    kill();
}