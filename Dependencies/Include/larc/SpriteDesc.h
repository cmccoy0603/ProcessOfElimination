/// \file SpriteDesc.h
/// \brief Interface for the sprite descriptor classes.

#ifndef __L4RC_ENGINE_SPRITEDESC_H__
#define __L4RC_ENGINE_SPRITEDESC_H__

#include "D3DDefines.h"

/// \brief The base sprite descriptor. 
///
/// Describes the sprite draw parameters shared by 2D and 3D sprites, even
/// the obscure ones that aren't used very often (such as alpha and tint).

class LSpriteDesc{
  public:
    UINT m_nSpriteIndex = 0; ///< Sprite index.
    UINT m_nCurrentFrame = 0; ///< Current animation frame.

    float m_fXScale = 1.0f; ///< Horizontal scale.
    float m_fYScale = 1.0f; ///< Vertical scale.

    float m_fRoll = 0.0f; ///< Z-axis rotation.

    XMFLOAT4 m_f4Tint = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f); ///< Color tint.
    float m_fAlpha = 1.0f; ///< Alpha channel, 0.0f for transparent, 1.0f for opaque.
      
    LSpriteDesc(); ///< Constructor.
    LSpriteDesc(UINT); ///< Constructor
}; //LSpriteDesc

/// \brief The 2D sprite descriptor. 
///
/// Describes the sprite draw parameters for 2D sprites.

class LSpriteDesc2D: public LSpriteDesc{
  public:
    Vector2 m_vPos = Vector2::Zero; ///< Position.

    LSpriteDesc2D(); ///< Constructor.
    LSpriteDesc2D(UINT, const Vector2&); ///< Constructor.
}; //LSpriteDesc2D

/// \brief The 3D sprite descriptor. 
///
/// Describes the sprite draw parameters for 3D sprites.

class LSpriteDesc3D: public LSpriteDesc{
  public:
    Vector3 m_vPos = Vector3::Zero; ///< Position.
    BoundingBox m_sAabb; ///< Axially aligned bounding box.

    float m_fYaw = 0.0f; ///< Y-axis rotation.
    float m_fPitch = 0.0f; ///< X-axis rotation.
    
    LSpriteDesc3D(const LSpriteDesc2D&, float); ///< Constructor.
    LSpriteDesc3D(); ///< Default constructor.
}; //LSpriteDesc3D

#endif //__L4RC_ENGINE_SPRITEDESC_H__