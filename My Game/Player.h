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

private:
    bool m_bDead = false; ///< Is dead or not.
    Vector2 moveDirection = Vector2::Zero;
    float speed = 500.0;

public:
    CObject(eSprite t, const Vector2& pos); ///< Constructor.

    void move(); ///< Move object.
    void kill(); ///< Kill me.
    bool IsDead(); ///< Query whether dead.

    const Vector2& GetPos(); //< Get position.
}; //CObject