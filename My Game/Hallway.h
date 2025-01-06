#pragma once
#include "Common.h"
#include "GameDefines.h"
#include "Room.h"
#include <vector>

class Hallway : public CCommon
{
public:
    Hallway();
    void CreatePath(Vector2 posOne, Room* roomOne, Vector2 posTwo, Room* roomTwo); ///<Create the hallway path between two points
    void ActivatePath();
    void DeActivatePath();

    Vector2 hallwayStart;
    Vector2 hallwayEnd;

    XMFLOAT4 exploredTint = XMFLOAT4(.5f, 1.25f, .5f, 1.0);

    vector<b2ShapeId> getShapes() { return hallwayShapes; }

    void Draw();
private:
    Vector2 GetCenter(Vector2 original, roomEdges edge, bool isFirst = true);
    std::vector<Vector2> getShortestPath(Vector2& start, Vector2& end);
    float EuclideanDistance(const Vector2& a, const Vector2& b);
    Vector2 SnapToGrid(const Vector2& pos);
    float m_fTileSize;
    vector<LSpriteDesc2D> hallwayTiles;
    vector<b2ShapeId> hallwayShapes;
    std::vector<roomEdges> directions = { roomEdges::TOP, roomEdges::BOTTOM, roomEdges::LEFT, roomEdges::RIGHT }; ///<The four directions:)
    roomEdges getEdge(const Vector2& tile, const Vector2& center);
    void createSegment(b2Vec2 pointOne, b2Vec2 pointTwo);
    bool isValid(Vector2& pos);
    float maxDistance;
    Vector2 midpoint;
    string roomEdgeToString(roomEdges edge);
    LSpriteDesc2D getTileClosestTo(Vector2 pos);
    bool isSegmentValid(Vector2 pt1, Vector2 pt2);

};

