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
    //bool m_bDead = false; ///< Is dead or not.

public:
    CObject(eSprite t, const Vector2& pos); ///< Constructor.

    void draw();
    void move(); ///< move object.
    void kill();
    bool isDead();
    virtual void onDeath();
}; //CObject#pragma once
