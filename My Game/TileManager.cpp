/// \file TileManager.cpp
/// \brief Code for the tile manager CTileManager.

#include "TileManager.h"
#include "SpriteRenderer.h"
#include "Abort.h"
#include "Renderer.h"
#include "Random.h"
#include "WallShape.h"
#include <Compound.h>
#include "RoomManager.h"
#include "Room.h"

#define TAB_WIDTH 4

/// Construct a tile manager using square tiles, given the width and height
/// of each tile.
/// \param n Width and height of square tile in pixels.

CTileManager::CTileManager(size_t n):
  m_fTileSize((float)n){
} //constructor

/// Delete the memory used for storing the map.

CTileManager::~CTileManager(){
  for(size_t i=0; i<m_nHeight; i++)
    delete [] m_chMap[i];

  delete [] m_chMap;
} //destructor

/// Delete the old map (if any), allocate the right sized chunk of memory for
/// the new map, and read it from the maps?
void CTileManager::LoadFloor(){
  if(m_chMap != nullptr){ //unload any previous maps
    for(size_t i=0; i<m_nHeight; i++)
      delete [] m_chMap[i];

    delete [] m_chMap;
  } //if

  //Find the size of the map. This should be easy pz... maybe
  m_nWidth = 0;
  m_nHeight = 0;
  size_t maxWidth = 0;

  m_fTileSize = m_pRoomManager->getTileSize();

  //Get the width and height of the map char array by using the room managers smallest and biggest coords
  float worldWidth = m_pRoomManager->m_greatestX - m_pRoomManager->m_smallestX;
  float worldHeight = m_pRoomManager->m_greatestY - m_pRoomManager->m_smallestY;

  printf("World Width: %f World Height %f\n", worldWidth, worldHeight);

  m_nWidth = ceil((worldWidth) / m_fTileSize);
  m_nHeight = ceil((worldHeight) / m_fTileSize);

  printf("Map size width %i height %i\n", m_nWidth, m_nHeight);

  //allocate space for the map 
  
  m_chMap = new char*[m_nHeight];

  for(size_t i=0; i<m_nHeight; i++)
    m_chMap[i] = new char[m_nWidth];

  //Now populate all the empty spaces with 'E'
  for (int i = 0; i < m_nHeight; ++i) {
      for (int j = 0; j < m_nWidth; ++j) {
          //Check for all cells that aren't already populated and give them E
          m_chMap[i][j] = 'E';
      }
  }


  //load the map information from the buffer to the map

  Vector2 mapStartPos = m_pRoomManager->getMapCenter();
  //Map center in index
  mapCenterX = m_nWidth / 2;
  mapCenterY = m_nHeight / 2;


  //Loop through every room in the floor map
  for (Room* room : m_pRoomManager->GetAllRooms()) {
      if (room == nullptr) {
          continue;
      }

      printf("In room with center %f %f\n", room->centerPos.x, room->centerPos.y);

      //Get the center of the room in map coords
      //int roomCenterX = (mapCenterX * room->centerPos.x) / (mapStartPos.x);
      //int roomCenterY = ((mapCenterY * room->centerPos.y) / (mapStartPos.y));

      int roomCenterX = (room->centerPos.x - m_pRoomManager->m_smallestX) / m_fTileSize;
      int roomCenterY = (room->centerPos.y - m_pRoomManager->m_smallestY) / m_fTileSize;


      //top left
      int topLeftX = roomCenterX - (room->m_rWidth / 2);
      int topLeftY = (roomCenterY - (room->m_rHeight / 2));

      printf("map center %i %i room center %i %i\n", mapCenterX, mapCenterY, roomCenterX, roomCenterY);
      printf("MapCenterY: %i room cnter y: %f map start pos %f\n", mapCenterY, room->centerPos.y, mapStartPos.y);

      //Now populate the map with the rooms character map
      for (int i = 0; i < room->m_rHeight; ++i) {
          for (int j = 0; j < room->m_rWidth; ++j) {
              //Get the character we're rocking with
              char tileChar = room->m_chMap[i][j];
              //get the according index for the total floor map
              int globalX = topLeftX + j;
              //int globalY = topLeftY + i;
              int globalY = m_nHeight - 1 - (topLeftY + i); ///<Try to convert it flipped y because larc hates me :(

              //Make sure they're in bounds
              if (globalX >= 0 && globalX < m_nWidth && globalY >= 0 && globalY < m_nHeight) {
                  m_chMap[globalY][globalX] = tileChar;
              }
          }
      }
  }

  printMap();

  m_vWorldSize = Vector2((float)m_nWidth, (float)m_nHeight)*m_fTileSize;
} //LoadMap

/*
/// This is for debug purposes so that you can verify that
/// the collision shapes are in the right places.
/// \param t Line sprite to be stretched to draw the line.

void CTileManager::DrawBoundingBoxes(eSprite t){
  for(auto& p: m_vecWalls)
    m_pRenderer->DrawCShapeBox(p);
} //DrawBoundingBoxes

//Make the wall compound shapes and add them to the static collision list (suffer)
void CTileManager::MakeWalls() {
    //Make four line segments
    CLineSegDesc lsSeg0;
    lsSeg0.m_fElasticity = 0.1f;
    lsSeg0.m_eMotionType = STATIC;
    CLineSegDesc lsSeg1(lsSeg0);
    CLineSegDesc lsSeg2(lsSeg0);
    CLineSegDesc lsSeg3(lsSeg0);

    //Loop through the list of wall bounding boxes
    for (auto i = m_vecWalls.begin(); i != m_vecWalls.end(); i++) {
        //Get the end points
        Vector2 topLeft = (*i).GetTopLeft();
        Vector2 bottomRight = (*i).GetBottomRt();
        Vector2 topRight = Vector2(bottomRight.x, topLeft.y);
        Vector2 bottomLeft = Vector2(topLeft.x, bottomRight.y);
        Vector2 center = Vector2(topLeft.x - ((*i).GetWidth() / 2), topLeft.y - ((*i).GetHt() / 2));
        
        //Set their end points
        lsSeg0.SetEndPts(topLeft, topRight);
        lsSeg1.SetEndPts(topLeft, bottomLeft);
        lsSeg2.SetEndPts(bottomLeft, bottomRight);
        lsSeg3.SetEndPts(topRight, bottomRight);

        //Make the line shapes and add them to the list
        CLineSeg* top = new CLineSeg(lsSeg0);
        CLineSeg* left = new CLineSeg(lsSeg1);
        CLineSeg* bottom = new CLineSeg(lsSeg2);
        CLineSeg* right = new CLineSeg(lsSeg3);

        //Give all of the lines a parent
        WallShape* wall = new WallShape(center);

        top->SetUserPtr(wall);
        left->SetUserPtr(wall);
        bottom->SetUserPtr(wall);
        right->SetUserPtr(wall);

        wallShapes.push_back(top);
        wallShapes.push_back(left);
        wallShapes.push_back(bottom);
        wallShapes.push_back(right);
    }
}
*/

//int roomCenterX = (room->centerPos.x - m_pRoomManager->m_smallestX) / m_fTileSize;
//int roomCenterY = (room->centerPos.y - m_pRoomManager->m_smallestY) / m_fTileSize;

/// Draw order is top-down, left-to-right so that the image
/// agrees with the map text file viewed in NotePad.
/// \param t Sprite type for a 3-frame sprite: 0 is floor, 1 is wall, 2 is an error tile. 
void CTileManager::Draw(eSprite t){
  LSpriteDesc2D desc; //sprite descriptor for tile
  desc.m_nSpriteIndex = (UINT)t; //sprite index for tile

  const int w = (int)ceil(m_nWinWidth/m_fTileSize) + 2; //width of window in tiles, with 2 extra
  const int h = (int)ceil(m_nWinHeight/m_fTileSize) + 2; //height of window in tiles, with 2 extra

  //printf("Window width %i Window Height %i\n", w, h);

  const Vector2 campos = m_pRenderer->GetCameraPos(); //camera position
  //Get camera position but in tiles
  int cameraCenterX = (campos.x - m_pRoomManager->m_smallestX) / m_fTileSize;
  int cameraCenterY = m_nHeight - (campos.y - m_pRoomManager->m_smallestY) / m_fTileSize;

  //printf("Camera pos X:%f Y:%f tile position %i %i\n", campos.x, campos.y, cameraCenterX, cameraCenterY);

  //The corners in tiles
  const int left = std::max(0, cameraCenterX - (w / 2));
  const int right = std::min(cameraCenterX + (w / 2), (int)m_nWidth - 1);
  const int top = std::max(0, cameraCenterY - (w / 2));
  const int bottom = std::min(cameraCenterY + (w / 2), (int)m_nHeight - 1);

  //printf("Left %i Right %i top %i bottom %i\n", left, right, top, bottom);



  const Vector2 topLeftCorner = campos + 0.5f * m_nWinWidth * Vector2(-1.0f, 1.0f); // top-left corner of the view

  //Get the center index of the map based off of the center position in world space
  const Vector2 mapCenter = m_pRoomManager->getMapCenter();

  //Get the bounds for the camera (the indices)
  //const int left = std::max(0, mapCenterX + (int)(round((topLeftCorner.x - mapCenter.x) / m_fTileSize)) - 1); // left bound
  //const int right = std::min(left + w, (int)m_nWidth - 1); // right bound
  //const int top = std::max(0, mapCenterY - (int)(round((topLeftCorner.y - mapCenter.y) / m_fTileSize)) + 1); // top bound
  //const int bottom = std::min(top + h, (int)m_nHeight - 1); // bottom bound
  /*
  for(int i=top; i<=bottom; i++) //for each column
    for(int j=left; j<=right; j++){ //for each row
        //Get the positions for the tiles
        //float xCoord = (j * m_fTileSize) + m_pRoomManager->m_smallestX;
        //float yCoord = (i * m_fTileSize) + m_pRoomManager->m_smallestY;

        //float xCoord = (j * mapCenter.x) / (mapCenterX);
        //float yCoord = (i * mapCenter.y) / (mapCenterY);

        //desc.m_vPos = Vector2(xCoord, yCoord);

        //
        desc.m_vPos.x = (j - mapCenterX) * m_fTileSize + mapCenter.x;
        desc.m_vPos.y = (mapCenterY - i) * m_fTileSize + mapCenter.y;

      switch(m_chMap[i][j]){ //select which frame of the tile sprite is to be drawn
        case 'F': desc.m_nCurrentFrame = 0; break; //floor
        case 'W': desc.m_nCurrentFrame = 1; break; //wall
        default:  desc.m_nCurrentFrame = 2; break; //empty tile
      } //switch

      m_pRenderer->Draw(&desc); //finally we can draw a tile
    } //for
    */
  for (int i = 0; i < m_nHeight; ++i) {
      for (int j = 0; j < m_nWidth; ++j) {
          desc.m_vPos.x = (j - mapCenterX - 9) * m_fTileSize + mapCenter.x;
          desc.m_vPos.y = (mapCenterY - i - 13) * m_fTileSize + mapCenter.y;

          switch (m_chMap[i][j]) { //select which frame of the tile sprite is to be drawn
          case 'F': desc.m_nCurrentFrame = 0; break; //floor
          case 'W': desc.m_nCurrentFrame = 1; break; //wall
          default:  desc.m_nCurrentFrame = 2; break; //empty tile
          } //switch

          m_pRenderer->Draw(&desc); //finally we can draw a tile
      }
  }

} //Draw


//Gets the tile type at a certain location
char CTileManager::getTileAt(Vector2 position) {
    //Get the index for the row and column of the 2d array
    const int row = std::fmax(0, (int)m_nHeight - (int)round(position.y / m_fTileSize) + 1);
    const int column = std::fmax(0, (int)round(position.x / m_fTileSize) - 1);

    //Check to see that they're in bounds
    bool isRowValid = (row >= 0 && row < m_nHeight);
    bool isColumnValid = (column >= 0 && column < m_nWidth);

    if (isRowValid && isColumnValid) {
        return m_chMap[row][column];
    }

    return ' ';
}

//Gets a random position in the tile map that is a floor position
Vector2* CTileManager::getFloorPos() {
    bool isValid = false;
    int count = 500;
    int randomRow = m_pRandom->randn(0, m_nHeight - 1);
    int randomCol = m_pRandom->randn(0, m_nWidth - 1);
    //Try to get a valid location for count number of times
    while (!isValid && count > 0) {
        if (m_chMap[randomRow][randomCol] == 'F') {
            isValid = true;
        }
        else
        {
            //Get a new coord
            randomRow = m_pRandom->randn(0, m_nHeight - 1);
            randomCol = m_pRandom->randn(0, m_nWidth - 1);
        }
        //Decrement count
        count--;
    }

    //Mak sure row bottom left is (0,0)
    int flippedRow = m_nHeight - 1 - randomRow;

    Vector2* pos = isValid ? getWorldCoord(flippedRow, randomCol) : nullptr;

    printf("Found valid floor at Row: %d Column: %d\n", randomRow, randomCol);
    if (isValid) {
        printf("Valid location at X:%f Y:%f\n", pos->x, pos->y);
    }
    else {
        printf("Not valid\n");
    }
    return pos;
}

//Converts m_cMap coordinate to a world cordinate
Vector2* CTileManager::getWorldCoord(int row, int column) {
    if (row < 0 || row >= m_nHeight || column < 0 || column >= m_nWidth) {
        return nullptr;
    }
    float x = column * m_fTileSize;
    float y = row * m_fTileSize;

    //Also push them to the center of the tile
    x += (m_fTileSize) / 2;
    y += (m_fTileSize) / 2;

    return new Vector2(x, y);
}

void CTileManager::printMap() {
    //print out the map
    for (int i = 0; i < m_nHeight; i++) {
        for (int j = 0; j < m_nWidth; j++) {
            printf("%c ", m_chMap[i][j]);
        }
        printf("\n");
    }
}
/*
/// Check whether a circle is visible from a point, that is, either the left
/// or the right side of the object (from the perspective of the point)
/// has no walls between it and the point. This gives some weird behavior
/// when the circle is partially hidden by a block, but it doesn't seem
/// particularly unnatural in practice. It'll do.
/// \param p0 A point.
/// \param p1 Center of circle.
/// \param r Radius of circle.
/// \return true If the circle is visible from the point.

const bool CTileManager::Visible(const Vector2& p0, const Vector2& p1, float r) const{
  bool visible = true;

  for(auto i=m_vecWalls.begin(); i!=m_vecWalls.end() && visible; i++){
    Vector2 direction = p0 - p1;
    direction.Normalize();
    const Vector2 norm = Vector2(-direction.y, direction.x);

    const float delta = std::min(r, 16.0f);

    //left-hand triangle
    const Vector3 v0(p0);
    const Vector3 v1(p1 + r*norm);
    const Vector3 v2(p1 + (r - delta)*norm);
    
    //right-hand triangle
    const Vector3 v3(p1 - r*norm);
    const Vector3 v4(p1 - (r - delta)*norm);

    visible = !(*i).Intersects(v0, v1, v2) || !(*i).Intersects(v0, v3, v4);
  } //for

  return visible;
} //Visible

/// Check whether a bounding sphere collides with one of the wall bounding boxes.
/// If so, compute the collision normal and the overlap distance. 
/// \param s Bounding sphere of object.
/// \param norm [out] Collision normal.
/// \param d [out] Overlap distance.
/// \return true if the bounding sphere overlaps a wall.

const bool CTileManager::CollideWithWall(
  BoundingSphere s, Vector2& norm, float& d) const
{
  bool hit = false; //return result, true if there is a collision with a wall

  for(auto i=m_vecWalls.begin(); i!=m_vecWalls.end() && !hit; i++){
    const BoundingBox& aabb = *i; //shorthand

    Vector3 corner[8]; //for corners of aabb
    aabb.GetCorners(corner);  //get corners of aabb
    s.Center.z = corner[0].z; //make sure they are at the same depth

    //the first 4 corners of aabb are the same as the last 4 but with different z

    hit = s.Intersects(aabb); //includes when they are touching

    if(hit){ //collision with either a point or an edge
      bool bPointCollide = false; //true if colliding with corner of bounding box

      for(UINT i=0; i<4 && !bPointCollide; i++) //check first 4 corners
        if(s.Contains(corner[i])){ //collision of bounding sphere with corner
          bPointCollide = true;
          Vector3 norm3 = s.Center - corner[i]; //vector from corner to sphere center
          norm = (Vector2)norm3; //cast to 2D
          d = s.Radius - norm.Length(); //overlap distance
          norm.Normalize(); //norm needs to be a unit vector
        } //if

      if(!bPointCollide){ //edge collide
        const float fLeft   = corner[0].x; //left of wall
        const float fRight  = corner[1].x; //right of wall
        const float fBottom = corner[1].y; //bottom of wall
        const float fTop    = corner[2].y; //top of wall

        const float epsilon = 0.01f; //small amount of separation

        if(s.Center.x <= fLeft){ //collide with left edge
          norm = -Vector2::UnitX; //normal
          d = s.Center.x - fLeft + s.Radius + epsilon; //overlap
        } //if

        else if(fRight <= s.Center.x){ //collide with right edge
          norm = Vector2::UnitX; //normal
          d = fRight - s.Center.x + s.Radius + epsilon; //overlap
        } //if
   
        else if(s.Center.y <= fBottom){ //collide with bottom edge
          norm = -Vector2::UnitY; //normal
          d = s.Center.y - fBottom + s.Radius + epsilon; //overlap
        } //if

        else if(fTop <= s.Center.y){ //collide with top edge
          norm = Vector2::UnitY; //normal
          d =  fTop - s.Center.y + s.Radius + epsilon; //overlap
        } //if 
      } //if
    } //if
  } //for

  return hit;
} //CollideWithWall


/// Check whether a bounding box collides with one of the wall bounding boxes.
/// If so, compute the collision normal and the overlap distance.
/// \param aabb Bounding box of the object.
/// \param norm [out] Collision normal.
/// \param d [out] Overlap distance.
/// \return true if the bounding box overlaps a wall.

const bool CTileManager::CollideWithWall(BoundingBox aabb, Vector2& norm, float& d) const
{
    bool hit = false;

    //Calculate Min and Max bounds of the aabb
    Vector3 aabbMin = aabb.Center - aabb.Extents;
    Vector3 aabbMax = aabb.Center + aabb.Extents;

    for (auto i = m_vecWalls.begin(); i != m_vecWalls.end() && !hit; i++) {
        BoundingBox wall = (*i);
        //Calculate Min and Max bounds of the wall bounding box
        Vector3 wallMin = wall.Center - wall.Extents;
        Vector3 wallMax = wall.Center + wall.Extents;

        //Check for overlap in each axis
        float overlapX = std::min(aabbMax.x, wallMax.x) - std::max(aabbMin.x, wallMin.x);
        float overlapY = std::min(aabbMax.y, wallMax.y) - std::max(aabbMin.y, wallMin.y);
        

        //If both overlaps are positive, we have a collision
        if (overlapX > 0 && overlapY > 0) {
            hit = true;

            printf("X Overlap %f Y Overlap %f\n", overlapX, overlapY);

            //Determine the axis with the minimum overlap to resolve the collision
            if (overlapX < overlapY) {
                //Collision along the X-axis
                norm = (aabb.Center.x < wall.Center.x) ? -Vector2::UnitX : Vector2::UnitX;
                d = overlapX;
            }
            else {
                //Collision along the Y-axis
                norm = (aabb.Center.y < wall.Center.y) ? -Vector2::UnitY : Vector2::UnitY;
                d = overlapY;
            }
        }
    }

    return hit;
}
*/