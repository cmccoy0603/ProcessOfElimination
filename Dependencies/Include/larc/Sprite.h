/// \file Sprite.h
/// \brief Interface for the sprite class LSprite.

#ifndef __L4RC_ENGINE_SPRITE_H__
#define __L4RC_ENGINE_SPRITE_H__

#include "Defines.h"

#include "TextureDesc.h"
#include "Component.h"

#include "DirectXCollision.h"

using namespace DirectX;

/// \brief The sprite. 
///
/// A sprite consists of textures for its animation frames
/// and the associated texture information.

class LSprite: public LComponent{
  private:
    LTextureDesc* m_pTextureDesc = nullptr; ///< Texture descriptor array for frames.
    RECT* m_pRect = nullptr; ///< Bounding rectangle in sprite sheet.
    size_t m_nNumFrames = 1; ///< Number of animation frames.

  public:
    LSprite(size_t); ///< Constructor.
    LSprite(size_t, RECT*); ///< Constructor.
    ~LSprite(); ///< Destructor.
    
    LTextureDesc& GetTextureDesc(const size_t=0); ///< Get texture descriptor.
    LTextureDesc* GetTextureDescPtr(); ///< Get texture descriptor array.
    void SetTextureDescPtr(LTextureDesc*); ///< Set texture descriptor array.
    bool GetRect(RECT&, const size_t=0) const; ///< Get bounding rectangle in sprite sheet.

    const float GetWidth(const UINT=0) const; ///< Get sprite width.
    const float GetHeight(const UINT=0) const; ///< Get sprite height.
    void GetSize(const UINT, float&, float&) const; ///< Get sprite width and height.
    void GetExtents(const UINT, XMUINT2&) const; ///< Get extents of sprite or sprite sheet/
    const size_t GetNumFrames() const; ///< Get number of frames.
}; //LSprite

#endif //__L4RC_ENGINE_SPRITE_H__
