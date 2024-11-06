/// \file Object.h
/// \brief Interface for the game object class CObject.

#pragma once

#include "GameDefines.h"
#include "Renderer.h"
#include "Common.h"
#include "Component.h"
#include "SpriteDesc.h"
#include "BaseObject.h"
#include <Shape.h>
#include <DynamicCircle.h>


/// \brief The game object. 
///
/// CObject is the abstract representation of an object.

class CObject :
    public CCommon,
    public LBaseObject
{
    friend class CObjectManager;
protected:
    Vector2 m_pVelocity;
    bool m_bDead = false; ///< Is dead or not.
    virtual void CollisionResponse(CObject*);

    CDynamicCircle* m_pShape = nullptr;

private:
    Vector2 m_vSpriteOffset;

public:
    CObject(eSprite t, const Vector2& pos); ///< Constructor.

    void draw();
    void move(); ///< move object.
    void Update();  ///<Update object

    virtual CShape* createShape();

    const CAabb2D& GetAABB() { return m_pShape->GetAABB(); }
    CDynamicCircle* GetShape() { return m_pShape; }
    eMotionType GetMotionType() { return m_pShape->GetMotionType(); }

    bool collisionActive = true;    //is this object able to collide

    void kill();
    bool isDead() { return m_bDead; }
    virtual void onDeath();

    void SetVelocity(Vector2 vel) { m_pVelocity = vel; }
    Vector2 GetVelocity() { return m_pVelocity; }

    teams team;
}; //CObject#pragma once
