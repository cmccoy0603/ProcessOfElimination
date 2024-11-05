/// \file Object.h
/// \brief Interface for the game object class CObject.

#pragma once

#include "GameDefines.h"
#include "Renderer.h"
#include "Common.h"
#include "Component.h"
#include "SpriteDesc.h"
#include "BaseObject.h"
#include "Shape.h"


/// \brief The game object. 
///
/// CObject is the abstract representation of an object.

class CObject :
    public CCommon,
    public LBaseObject
{
    friend class CObjectManager;
protected:
    bool m_bDead = false; ///< Is dead or not.
    virtual void CollisionResponse(const CObject*);
    virtual void CollisionResponse(const BoundingBox&, const Vector2&, CObject*);
    virtual void CollisionResponse(const Vector2&, float d);
private:
    CShape* m_pShape = nullptr;
    Vector2 m_vSpriteOffset;

public:
    CObject(CShape* p, eSprite t, const Vector2& pos); ///< Constructor.

    void draw();
    void move(); ///< move object.
    void Update();  ///<Update object

    const CAabb2D& GetAABB() { return m_pShape->GetAABB(); }
    CShape* GetShape() { return m_pShape; }
    eMotionType GetMotionType() { return m_pShape->GetMotionType(); }

    bool collisionActive = true;    //is this object able to collide

    void kill();
    bool isDead() { return m_bDead; }
    virtual void onDeath();

    teams team;
}; //CObject#pragma once
