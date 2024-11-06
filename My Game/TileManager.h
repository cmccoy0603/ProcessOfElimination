/// \file TileManager.h
/// \brief Interface for the tile manager CTileManager.

#ifndef __L4RC_GAME_TILEMANAGER_H__
#define __L4RC_GAME_TILEMANAGER_H__

#include <vector>

#include "Common.h"
#include "Settings.h"
#include "Sprite.h"
#include "GameDefines.h"
#include <Component.h>
#include <Shape.h>

/// \brief The tile manager.
///
/// The tile manager is responsible for the tile-based background.

class CTileManager: 
  public CCommon, 
  public LComponent,
  public LSettings
{
  private:
    size_t m_nWidth = 0; ///< Number of tiles wide.
    size_t m_nHeight = 0; ///< Number of tiles high.

    float m_fTileSize = 0.0f; ///< Tile width and height.

    char** m_chMap = nullptr; ///< The level map.

    std::vector<CAabb2D> m_vecWalls; ///< AABBs for the walls.

    void MakeBoundingBoxes(); ///< Make bounding boxes for walls.
    void MakeWalls();  ///< Make wall compound shapes

  public:
    CTileManager(size_t); ///< Constructor.
    ~CTileManager(); ///< Destructor.

    void LoadMap(char*); ///< Load a map.
    void Draw(eSprite); ///< Draw the map with a given tile.
    void DrawBoundingBoxes(eSprite); ///< Draw the bounding boxes.
    Vector2* getWorldCoord(int row, int column); ///<Convert map coodrdinate to world position
    char getTileAt(Vector2 pos);    ///< Get the tile at a position
    Vector2* getFloorPos();          ///< Randomly gets a valid floor location

    std::vector<CShape*> wallShapes;
    
    const bool Visible(const Vector2&, const Vector2&, float) const; ///< Check visibility.
    const bool CollideWithWall(BoundingSphere, Vector2&, float&) const; ///< Object-wall collision test.
    const bool CollideWithWall(BoundingBox aabb, Vector2&, float&) const; ///< Object-wall collision test but with boxes
}; //CTileManager

#endif //__L4RC_GAME_TILEMANAGER_H__