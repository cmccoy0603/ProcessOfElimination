#pragma once
#include "Common.h"
#include <Settings.h>
#include <Component.h>
#include <vector>

class Room;

class RoomManager :
	public CCommon,
	public LComponent,
	public LSettings
{
public:
	RoomManager(size_t tileSize);
	bool GenerateFloor(int* = nullptr);	///<Generates a floor for the map. Takes an optional int (num rooms)
	std::vector<BoundingBox> roomBounds;
	std::vector<std::vector<Room*>> roomMap;
	Vector2 GetRandomPos(Room*);	///<Gets a random position in a room (valid)
	float getTileSize() { return m_fTileSize; }

private:
	float numRooms = 5;		///<Number of rooms on 
	float m_fTileSize = 0.0f; ///< Tile width and height.
	Room* generateRoom(Vector2 centerPos);	///<Basically makes a new room at the location and sets certain values
	Room* generateHallway(Vector2 centerPos, hallwayType type);
	void onRoomEnter();		///<What should happen when a room is entered

};

