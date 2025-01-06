/// \file Renderer3D.h
/// \brief Interface for the 3D renderer LRenderer3D.

#ifndef __L4RC_ENGINE_RENDERER3D_H__
#define __L4RC_ENGINE_RENDERER3D_H__

#include "D3DDefines.h"
#include "Settings.h"
#include "BaseCamera.h"
#include "Component.h"
#include "CameraCommon.h"
#include "Window.h"
#include "TextureDesc.h"
#include "SpriteDesc.h"

using namespace DirectX;
using namespace Microsoft::WRL;
using namespace DX;

/// \brief The renderer.
///
/// The renderer uses DirectX 12 and DirectXTK 12.

class LRenderer3D: 
  public IDeviceNotify, 
  public LComponent,
  public LCameraCommon,
  public LWindow
{
  private:
    std::vector<ComPtr<ID3D12Resource>> m_pTexture; ///< Texture list.
    bool m_bUseDepthStencil = true; ///< Whether to use z-buffering.

    void CreateDeviceDependentResources(); ///< Create device dependent resources.

  protected:
    std::unique_ptr<GraphicsMemory> m_pGraphicsMemory; ///< Pointer to graphics memory.
    std::unique_ptr<DescriptorHeap> m_pDescriptorHeap; ///< Pointer to a descriptor heap.
    UINT m_nNumResourceDesc = 0; ///< Number of resource descriptors in descriptor heap.

    std::unique_ptr<CommonStates> m_pStates; ///< Pointer to render state object.

    std::unique_ptr<SpriteBatch> m_pSpriteBatch; ///< SpriteBatch object for rendering sprites in screen space (from the DirectXTK).
    std::unique_ptr<PrimitiveBatch<VertexPositionColor>> m_pPrimitiveBatch; ///< PrimitiveBatch  object from the DirectXTK.
    std::unique_ptr<SpriteBatch> m_pTextSpriteBatch; ///< SpriteBatch object for rendering text in screen space.
    std::unique_ptr<SpriteFont> m_pFont; ///< Text font.

    std::unique_ptr<DeviceResources> m_pDeviceResources; ///< Pointer to device resources.
    ID3D12Device* m_pD3DDevice = nullptr; ///< Pointer to the D3D device.
    ResourceUploadBatch* m_pResourceUpload = nullptr; ///< Pointer to the resource upload batch object.

    ID3D12GraphicsCommandList* m_pCommandList = nullptr; ///< Pointer to the command list.
    ID3D12DescriptorHeap* m_pHeaps[2]; ///< A pair of pointers to heaps.
    
    RenderTargetState m_RenderTargetState; ///< The render target state.
    
    XMVECTORF32 m_f32BgColor = Colors::White; ///< The default background color.

    void CreateDDSTexture(_In_z_ const wchar_t*, LTextureDesc&); ///< Load a texture from a DirectDraw surface file (contains mipmaps).
    void CreateWICTexture(_In_z_ const wchar_t*, LTextureDesc&); ///< Load a texture from a an image file (does not contain mipmaps).
    void ProcessTexture(_In_ ComPtr<ID3D12Resource>, LTextureDesc&); ///< Process a loaded texture.
    
    void LoadScreenFont(); ///< Load screen font.

  public:
    LRenderer3D(); ///< Constructor.
    virtual ~LRenderer3D(); ///< Destructor.
    
    void Initialize(bool=true); ///< Initialize renderer.

    void LoadTexture(const char*, LTextureDesc&); ///< Load texture.
    void LoadTextureFile(const char*, LTextureDesc&); ///< Load texture from file.
    
    void BeginResourceUpload(); ///< Begin uploading textures.
    void EndResourceUpload(); ///< End uploading textures.

    virtual void BeginFrame(); ///< Begin frame.
    virtual void EndFrame(); ///< End frame.

    void SetBgColor(const XMVECTORF32&); ///< Set default background color.

    void DrawScreenText(const char*, const Vector2&, XMVECTORF32 = Colors::Black); ///< Draw screen text.
    void DrawScreenText(const wchar_t*, const Vector2&, XMVECTORF32 = Colors::Black); ///< Draw screen text, wide version.

    void DrawCenteredText(const char*, XMVECTORF32 = Colors::Black); ///< Draw centered text.
    void DrawCenteredText(const wchar_t*, XMVECTORF32 = Colors::Black); ///< Draw centered text, wide version.
 
    void SaveScreenShot(); ///< Save a screenshot.

    // IDeviceNotify
    virtual void OnDeviceLost() override; ///< Handler for device lost notification.
    virtual void OnDeviceRestored() override; ///< Handler for device restored notification.
}; //LRenderer3D

#endif //__L4RC_ENGINE_RENDERER3D_H__
