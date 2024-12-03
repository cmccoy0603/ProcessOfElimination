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
    void Draw();
private:
    Vector2 GetCenter(Vector2 original, roomEdges edge, bool isFirst = true);
    std::vector<Vector2> getShortestPath(Vector2& start, Vector2& end);
    float EuclideanDistance(const Vector2& a, const Vector2& b);
    Vector2 SnapToGrid(const Vector2& pos);
    float m_fTileSize;
    vector<LSpriteDesc2D> hallwayTiles;
    std::vector<roomEdges> directions = { roomEdges::TOP, roomEdges::BOTTOM, roomEdges::LEFT, roomEdges::RIGHT }; ///<The four directions:)
    bool isValid(Vector2& pos);
    float maxDistance;
    Vector2 midpoint;

};

