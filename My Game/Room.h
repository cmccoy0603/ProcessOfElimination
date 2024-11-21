#pragma once
#include <vector>
#include "Common.h"
#include <Component.h>
#include <Settings.h>
#include <Shape.h>
#include <map>
#include "Chest.h"

class Room :
	public CCommon,
	public LComponent,
	public LSettings
{
private:
	bool isActive = false;
	bool visited = false;
	int roomCenterX;
	int roomCenterY;
	float tileSize;
	char* fileName;

	void MakeRoom();
	void MakeWalls();
	void MakeDoors();

	Chest* roomChest;

	std::vector<BoundingBox> m_vecWalls; ///< Bounding boxes for the walls
	std::vector<Vector2> possibleDoorPositions;	///<The world positions of the center of each door
	BoundingBox m_aAbb;	///<The rooms bounding box but directX

public:
	Room(char*);
	~Room();
	size_t m_rWidth;	///<The width of the room (in tiles not pixels)
	size_t m_rHeight;	///<The height of the room in tiles

	roomTypes type;


	Vector2* getFloorPos();    ///< Randomly gets a valid floor location
	Vector2* getWorldCoord(int row, int column); ///<Convert map coodrdinate to world position

	BoundingBox GetDirectXBounds() { return m_aAbb; }
	Vector2 centerPos;	///<Center of the room in world space

	char** m_chMap = nullptr; ///< The character tile map of the room
	std::vector<Vector2> GetDoorPositions() { return possibleDoorPositions; }
	void RemoveDoorPosition(Vector2 pos);
	std::map<Vector2, roomEdges> edgeMap;

	void EnterRoom();	///<What happens when a playwer enters the room
	void ExitRoom();	///<What happens when a player exits the room
	void MakeBoundingBoxes(); ///< Make bounding boxes for walls
	void DrawBoundingBoxes();

	void Draw(eSprite); ///< Draw the map with a given tile.

	void PrintMap();
};

