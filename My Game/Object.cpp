/// \file Object.cpp
/// \brief Code for the game object class CObject.

#include "Object.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"

CObject::CObject(eSprite t, const Vector2& pos) :
    LBaseObject(t, pos) {
    m_vSpriteOffset = Vector2(0.0f);

    m_aAbb.Center = Vector3(pos);
    m_aAbb.Extents = Vector3(Vector2(15, 15));

    bodyDef = b2DefaultBodyDef();
    bodyDef.position = { pos.x, pos.y };
    bodyDef.type = b2_dynamicBody;
    bodyDef.fixedRotation = true;
    bodyDef.userData = this;    //userdata is an unspecified pointer you can put whatever you want in, for our game userdata should point to the game object that the physics body is attached to so we can retreive it when handling collisions 
} //constructor

void CObject::createShape() {
    float w, h;
    m_pRenderer->GetSize(m_nSpriteIndex, w, h);
    w *= m_fXScale;
    h *= m_fYScale;
    float radius = std::fmax(w, h);
    bodyId = b2CreateBody(worldId, &bodyDef);
    b2Circle circle = { {0, 0}, radius };
    b2ShapeDef shapeDef = b2DefaultShapeDef();
    shapeDef.filter.categoryBits = collisionTypes::Environment;
    shapeDef.filter.maskBits = collisionTypes::Environment | collisionTypes::Enemies | collisionTypes::PlayerLayer | collisionTypes::FriendlyProjectiles | collisionTypes::EnemyProjectiles;

    b2CreateCircleShape(bodyId, &shapeDef, &circle);
    shapeCreated = true;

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

    m_aAbb.Center = Vector3(m_vPos);
} //move

void CObject::CollisionResponse(CObject* obj) {
    if (obj == nullptr) return;
    if (m_bDead || obj->isDead()) return; // dead, bail out
}

void CObject::kill() {
    m_bDead = true;
}


void CObject::onDeath() {
    //Should be overriden by children
    kill();
}

void CObject::slow() {
}