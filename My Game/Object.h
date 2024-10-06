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
    bool m_bDead = false; ///< Is dead or not.
    bool m_bStatic = false;
    Vector2 m_hitboxSize;
//private:
    
public:
    CObject(eSprite t, const Vector2& pos); ///< Constructor.

    void draw();
    void move(); ///< move object.
    void kill();
    bool isDead();
    virtual void CollisionResponse(const Vector2&, float,
        CObject* = nullptr); ///< Collision response.
    bool CheckCollision(const CObject& other) const;
    virtual Vector2 getHitboxSize() const = 0;
}; //CObject#pragma once
