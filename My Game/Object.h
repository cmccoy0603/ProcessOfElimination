/// \file Object.h
/// \brief Interface for the game object class CObject.

#pragma once

#include "GameDefines.h"
#include "Renderer.h"
#include "Common.h"
#include "Component.h"
#include "SpriteDesc.h"
#include "BaseObject.h"

/// \brief The game object. 
///
/// CObject is the abstract representation of an object.

class CObject :
    public CCommon,
    public LBaseObject
{
    friend class CObjectManager;
protected:
	bool m_bStatic = true; ///< Is static or not.
    bool m_shouldPush = true;   ///<If the object should push another object in collision (no projectiles)
    bool m_bDead = false; ///< Is dead or not.
    virtual void CollisionResponse(const BoundingBox&, const Vector2&, CObject*);
    virtual void CollisionResponse(const Vector2&, float d);
private:
    Vector2 m_vVelocity = Vector2::Zero;  ///< Velocity of the object.
	BoundingSphere m_Sphere; ///< Bounding sphere.
	BoundingBox m_Aabb; ///< Axis-aligned bounding box.
    //bool CheckOverlap(const BoundingBox& , const BoundingBox&, Vector2& , Vector2& ) const;

	void CreateBoundingShapes(); ///< Create bounding shapes.
public:
    CObject(eSprite t, const Vector2& pos); ///< Constructor.

    void draw();
    void move(); ///< move object.
    BoundingSphere GetSphere() { return m_Sphere; }
    BoundingBox GetBox() { return m_Aabb; }

    bool collisionActive = true;    //is this object able to collide

    void kill();
    bool isDead() { return m_bDead; }
    virtual void onDeath();

    teams team;
}; //CObject#pragma once
