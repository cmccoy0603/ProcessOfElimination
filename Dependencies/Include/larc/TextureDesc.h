/// \file TextureDesc.h
/// \brief Interface for the texture descriptor LTextureDesc.

#ifndef __L4RC_ENGINE_TEXTUREDESC_H__
#define __L4RC_ENGINE_TEXTUREDESC_H__

/// \brief The texture descriptor.
///
/// The texture descriptor describes a texture,
/// most importantly (in DirectX 12) its texture index and
/// resource descriptor index.

class LTextureDesc{
  public:
    UINT m_nTextureIndex = 0; ///< Texture index.
    UINT m_nResourceDescIndex = 0; ///< Resource descriptor index.

    UINT m_nWidth = 0; ///< Width in pixels.
    UINT m_nHeight = 0; ///< Height in pixels.
}; //LTextureDesc

#endif //__L4RC_ENGINE_TEXTUREDESC_H__
