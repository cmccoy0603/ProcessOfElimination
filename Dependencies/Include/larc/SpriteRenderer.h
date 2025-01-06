/// \file SpriteRenderer.h
/// \brief Interface for the sprite renderer LSpriteRenderer.

#ifndef __L4RC_ENGINE_SPRITERENDERER_H__
#define __L4RC_ENGINE_SPRITERENDERER_H__

#include "Sprite.h"
#include "Renderer3D.h"
#include "Abort.h"

#include <map>

/// \brief Render mode type.
///
/// Render modes supported are batched 2D (which uses SpriteBatch
/// from DirectXTK 12 for speed), and unbatched 2D and 3D.

enum class eSpriteMode{Batched2D, Unbatched2D, Unbatched3D}; 

///\brief The sprite renderer class.
///
/// A renderer that will draw sprites in 2D and 3D.

class LSpriteRenderer: public LRenderer3D{
  protected: 
    eSpriteMode m_eRenderMode = eSpriteMode::Batched2D; ///< Sprite render mode.

    LBaseCamera* m_pCamera = nullptr; ///< Pointer to the camera.
    
    LSprite** m_pSprite = nullptr; ///< Sprite pointers.
    size_t m_nNumSprites = 0; ///< Number of sprites.

    std::unique_ptr<BasicEffect> m_pSpriteEffect; ///< Sprite effect.
    std::map<std::string, UINT> m_mapNameToIndex; ///< Map tag name to sprite index.
    
    void LoadByIndex(UINT, const char*); ///< Load sprite by index.
    LSprite* Load(UINT, const char*, const char*, UINT); ///< Load sprite.
    void CreateEffect(); ///< Create effect.

  protected:
    GraphicsResource m_VertexBuffer; ///< Vertex buffer.
    GraphicsResource m_IndexBuffer; ///< Index buffer.
    UINT m_nIndexCount = 0; ///< Number of indexes in the index buffer.

    std::shared_ptr<D3D12_VERTEX_BUFFER_VIEW> m_pVBufView; ///< Vertex buffer view.
    std::shared_ptr<D3D12_INDEX_BUFFER_VIEW>  m_pIBufView; ///< Index buffer view.

    float m_fCurZ = FLT_MAX; ///< Current depth for unbatched 2D rendering.
    
    void CreateVertexBuffer(); ///< Create vertex buffer.
    void CreateIndexBuffer();  ///< Create index buffer.

  public:
    LSpriteRenderer(eSpriteMode); ///< Constructor.
    virtual ~LSpriteRenderer(); ///< Destructor.
    
    template<class t> void Initialize(t n); ///< Initialize.

    void BeginFrame(); ///< Begin frame.
    void EndFrame(); ///< End frame.
    
    void Draw(const LSpriteDesc2D*); ///< Draw single 2D sprite.
    template<class t> void Draw(t, const Vector2&, float=0); ///< Draw single 2D sprite.
    template<class t> void DrawLine(t, const Vector2&, const Vector2&); ///< Draw 2D line.
    template<class t> void DrawBoundingBox(t, const BoundingBox&); ///< Draw AABB.
    void Draw(const LSpriteDesc3D*); ///< Draw single 3D sprite.
    void Draw(std::vector<LSpriteDesc3D>&); ///< Draw list of 3D sprites.

    void SetCameraPos(const Vector3&); ///< Set camera position.
    const Vector3& GetCameraPos() const; ///< Get camera position.
    
    template<class t> void Load(t, const char*); ///< Load sprite.
    
    template<class t> const float GetWidth(t) const; ///< Get sprite width.
    template<class t> const float GetHeight(t) const; ///< Get sprite height.
    template<class t> void GetSize(t, float&, float&) const; ///< Get sprite size.
    template<class t> void GetSize(t, UINT, float&, float&) const; ///< Get sprite size.

    template<class t> const size_t GetNumFrames(t) const;  ///< Get number of frames.

    const BoundingBox GetAabb(int, int) const; ///< Get bounding box.
    const bool BoxInFrustum(const BoundingBox&) const; ///< Does the box overlap the view frustum?
}; //LSpriteRenderer

////////////////////////////////////////////////////////////////////////////////

/// Reserve space for the sprites, create sprite effect and create vertex and
/// index buffers if the renderer is not in batched mode.
/// \tparam t Sprite enumerated type.
/// \param n Number of sprites.

template<class t> void LSpriteRenderer::Initialize(t n){
  LRenderer3D::Initialize();
  
  m_nNumSprites = (size_t)n;
  m_pSprite = new LSprite*[m_nNumSprites];
  
  for(int i=0; i<m_nNumSprites; i++)
    m_pSprite[i] = nullptr;

  CreateEffect(); //create sprite effect
  
  if(m_eRenderMode != eSpriteMode::Batched2D){
    CreateVertexBuffer(); //create and load vertex buffer
    CreateIndexBuffer(); //create and load index buffer
  } //if
} //Initialize

/// Load information about a sprite from global variable `g_xmlSettings`,
/// then load the sprite images as per that information. Abort if something
/// goes wrong. Uses `LoadByIndex()` to do the actual work.
/// \tparam t Sprite enumerated type.
/// \param e Sprite type.
/// \param name Sprite name in XML file.

template<class t> void LSpriteRenderer::Load(t e, const char* name){
  LoadByIndex((UINT)e, name);
} //Load

/// Shorthand for drawing a 2D sprite with only index, position, and
/// orientation. The other sprite descriptor fields are set to default values.
/// \tparam t Enumerated type for sprites.
/// \param n Sprite type.
/// \param pos Position in world space.
/// \param a Orientation angle (roll) in radians.

template<class t>
void LSpriteRenderer::Draw(t n, const Vector2& pos, float a){
  LSpriteDesc2D desc;

  desc.m_nSpriteIndex = (UINT)n;
  desc.m_vPos = pos;
  desc.m_fRoll = a;

  Draw(&desc);
} //Draw

/// Draw a line by or by stretching a sprite, which is assumed to contain
/// a short line segment.
/// \tparam t Enumerated type for sprites.
/// \param n Line sprite type.
/// \param p0 Position of one end of the sprite in world space.
/// \param p1 Position of the other end of the sprite in world space.
  
template<class t>
void LSpriteRenderer::DrawLine(t n, const Vector2& p0, const Vector2& p1){ 
  LSpriteDesc2D d; //sprite descriptor for line sprite
  d.m_nSpriteIndex = (UINT)n; //line sprite index
 
  const Vector2 dv = p0 - p1; //vector from p1 to p0
  d.m_fRoll = atan2f(dv.y, dv.x); //orientation angle

  const float w = GetWidth(n); //width of line sprite

  if(m_eRenderMode == eSpriteMode::Batched2D ||
    m_eRenderMode == eSpriteMode::Unbatched2D)
  {
    d.m_fXScale = dv.Length()/w;
    d.m_vPos = 0.5f*(p0 + p1);
    Draw(&d); //draw stretched line
  } //if

  else ABORT("Don't call LSpriteRenderer::DrawLine in Unbatched3D mode ");
} //DrawLine

/// Draw an axially aligned bounding box.
/// \tparam t Enumerated type for sprites.
/// \param n Line sprite type for AABB edges.
/// \param aabb An axially aligned bounding box.

template<class t>
void LSpriteRenderer::DrawBoundingBox(t n, const BoundingBox& aabb){
  const Vector3& center = aabb.Center; //shorthand
  const Vector3& extent = aabb.Extents; //shorthand
  
  //the 4 corners of the 2D AABB (ignoring the z-coordinate)
  const Vector2 topleft(    center.x - extent.x, center.y + extent.y);
  const Vector2 topright(   center.x + extent.x, center.y + extent.y);
  const Vector2 bottomleft( center.x - extent.x, center.y - extent.y);
  const Vector2 bottomright(center.x + extent.x, center.y - extent.y);
  
  //draw the 4 sides
  DrawLine(n, topleft, topright); //top
  DrawLine(n, bottomleft, bottomright); //bottom
  DrawLine(n, topleft, bottomleft); //left
  DrawLine(n, topright, bottomright); //right
} //DrawBoundingBox

/// Reader function for number of frames in sprite.
/// \tparam t Sprite enumerated type.
/// \param e Sprite type.
/// \return Number of frames in sprite.

template<class t>
const size_t LSpriteRenderer::GetNumFrames(t e) const{
  const UINT n = (UINT)e; //sprite index
  return m_pSprite[n]? m_pSprite[n]->GetNumFrames(): 0;
} //GetNumFrames

/// Reader function for the width and height of frame zero of a sprite.
/// \tparam t Sprite enumerated type.
/// \param e Sprite type.
/// \param x [out] Width of frame in pixels.
/// \param y [out] Height of frame in pixels.

template<class t>
void LSpriteRenderer::GetSize(t e, float& x, float& y) const{
  return GetSize(e, 0, x, y);
} //GetSize

/// Reader function for the width and height of a sprite frame.
/// \tparam t Sprite enumerated type.
/// \param e Sprite type.
/// \param m [in] Frame number, assumed to be in range.
/// \param x [out] Width of frame in pixels.
/// \param y [out] Height of frame in pixels.

template<class t>
void LSpriteRenderer::GetSize(t e, UINT m, float& x, float& y) const{
  const UINT n = (UINT)e; //sprite index
  if(m_pSprite[n] == nullptr)x = y = 0;
  else m_pSprite[n]->GetSize(m, x, y);
} //GetSize

/// Reader function for the height of frame zero of a sprite.
/// \tparam t Sprite enumerated type.
/// \param e Sprite type.
/// \return Height in pixels.

template<class t>
const float LSpriteRenderer::GetHeight(t e) const{
  const UINT n = (UINT)e; //sprite index
  return m_pSprite[n]? m_pSprite[n]->GetHeight(): 0;
} //GetHeight

/// Reader function for the width of frame zero of a sprite.
/// \tparam t Sprite enumerated type.
/// \param e Sprite type.
/// \return Width in pixels.

template<class t>
const float LSpriteRenderer::GetWidth(t e) const{
  const UINT n = (UINT)e; //sprite index
  return m_pSprite[n]? m_pSprite[n]->GetWidth(): 0;
} //GetWidth

#endif //__L4RC_ENGINE_SPRITERENDERER_H__
