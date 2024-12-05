/// \file Object.h
/// \brief Interface for the game object class CObject.

#pragma once

#include "GameDefines.h"
#include "Renderer.h"
#include "Common.h"
#include "Component.h"
#include "SpriteDesc.h"
#include "BaseObject.h"
#include "box2d/box2d.h"

/// \brief The game object. 
///
/// CObject is the abstract representation of an object.

class CObject:
    public CCommon,
    public LBaseObject
{
    friend class CObjectManager;
protected:
    Vector2 m_pVelocity;
    bool m_bDead = false; ///< Is dead or not.
    virtual void CollisionResponse(CObject*);
    b2BodyDef bodyDef;
    b2ShapeDef shapeDef;
    bool shapeCreated = false;
    BoundingBox m_aAbb;

private:
    Vector2 m_vSpriteOffset;

public:
    CObject(eSprite t, const Vector2& pos); ///< Constructor.

    void move(); ///< move object.

    void kill();
    bool isDead() { return m_bDead; }
    virtual void onDeath();

    virtual void SetVelocity(Vector2 vel) { m_pVelocity = vel; }
    Vector2 GetVelocity() { return m_pVelocity; }

    virtual void createShape();

    BoundingBox getBounds() { return m_aAbb; }

    teams team;

    b2BodyId bodyId;

    virtual void slow();


}; //CObject#pragma once
