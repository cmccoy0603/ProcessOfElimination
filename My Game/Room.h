#pragma once
#include <vector>
#include "Common.h"
#include <Component.h>
#include <Settings.h>
#include <Shape.h>
#include <map>

class Room :
	public CCommon,
	public LComponent,
	public LSettings
{
private:
	bool isActive = false;
	bool visited = false;
	char* fileName;

	void MakeRoom();
	void MakeWalls();
	void MakeDoors();

	std::vector<CAabb2D> m_vecWalls; ///< Bounding boxes for the walls
	std::vector<CShape*> wallShapes;
	std::vector<Vector2> possibleDoorPositions;	///<The world positions of the center of each door
	CAabb2D roomBounds;	///<The whole room bound
	BoundingBox m_aAbb;	///<The rooms bounding box but directX

public:
	Room(char*);
	size_t m_rWidth;	///<The width of the room (in tiles not pixels)
	size_t m_rHeight;	///<The height of the room in tiles

	CAabb2D GetRoomBounds() { return roomBounds; }
	BoundingBox GetDirectXBounds() { return m_aAbb; }
	Vector2 centerPos;	///<Center of the room in world space

	char** m_chMap = nullptr; ///< The character tile map of the room
	std::vector<CShape*> GetRoomWalls() { return wallShapes; }
	std::vector<Vector2> GetDoorPositions() { return possibleDoorPositions; }
	std::map<Vector2, roomEdges> edgeMap;

	void EnterRoom();	///<What happens when a playwer enters the room
	void MakeBoundingBoxes(); ///< Make bounding boxes for walls
	void DrawBoundingBoxes();

	void PrintMap();
};

