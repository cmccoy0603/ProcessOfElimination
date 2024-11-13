#pragma once
#include <vector>
#include "Common.h"
#include <Component.h>
#include <Settings.h>
#include <Shape.h>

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

	std::vector<CAabb2D> m_vecWalls; ///< Bounding boxes for the walls
	std::vector<CShape*> wallShapes;
	CAabb2D roomBounds;	///<The whole room bound

public:
	Room(char*);
	size_t m_rWidth;	///<The width of the room (in tiles not pixels)
	size_t m_rHeight;	///<The height of the room in tiles

	CAabb2D GetRoomBounds() { return roomBounds; }
	Vector2 centerPos;	///<Center of the room in world space

	char** m_chMap = nullptr; ///< The character tile map of the room
	std::vector<CShape*> GetRoomWalls() { return wallShapes; }

	void EnterRoom();	///<What happens when a player enters the room
	void MakeBoundingBoxes(); ///< Make bounding boxes for walls
	void DrawBoundingBoxes();

	void PrintMap();
	void PrintLeftColumn();
};

