/// \file Object.cpp
/// \brief Code for the game object class CObject.

#include "Object.h"
#include "ComponentIncludes.h"
#include "DynamicCircle.h"
#include "ObjectManager.h"

CObject::CObject(eSprite t, const Vector2& pos) :
    LBaseObject(t, pos) {
    m_vSpriteOffset = Vector2(0.0f);
} //constructor


void CObject::draw() {
    m_pRenderer->Draw(this);
    CAabb2D box = GetAABB();
    m_pRenderer->DrawCShapeBox(box);
}

void CObject::move() {
    //Don't preform any code if you're dead
    if (isDead()) {
        return;
    }
} //move

void CObject::Update() {
    if (isDead() || m_pShape == nullptr) {
        return;
    }
    if (m_pShape->GetMotionType() == DYNAMIC) {
        m_vPos = m_pShape->GetPos();
    } //else if

    else {
        const float a = m_pShape->GetOrientation();
        const Vector2& v0 = m_vSpriteOffset;
        const float x = v0.x * cos(a) - v0.y * sin(a);
        const float y = v0.x * sin(a) + v0.y * cos(a);

        m_vPos = m_pShape->GetPos() + Vector2(x, y);
        m_fRoll = a;
    } //else 
}

void CObject::CollisionResponse(CObject* obj) {
    if (m_bDead || obj->isDead()) return; // dead, bail out
}

void CObject::kill() {
    m_bDead = true;
}


void CObject::onDeath() {
    //Should be overriden by children
    kill();
}

//Make the shape for the object. Most default shapes will just be a bounding circle (dynamic)
CShape* CObject::createShape() {
    CDynamicCircleDesc d;

    //How bouncy the shape is. 0 is no bounce, 1 is all bounce. Uh just do a mid value for now
    d.m_fElasticity = 0.5f;

    d.m_vPos = m_vPos;
    float w, h; //sprite width and height
    m_pRenderer->GetSize(m_nSpriteIndex, w, h);
    w *= m_fXScale;
    h *= m_fYScale;

    d.m_fRadius = std::fmax(w,h) / 2;

    m_pShape = dynamic_cast<CDynamicCircle*>(m_pObjectManager->MakeShape(&d));

    return m_pShape;
}