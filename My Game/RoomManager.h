#pragma once
#include "Common.h"
#include <Settings.h>
#include <Component.h>
#include <vector>
#include "RoomNode.h"
#include <unordered_set>

class Room;

class RoomManager :
	public CCommon,
	public LComponent,
	public LSettings
{
public:
	RoomManager(size_t tileSize);
	~RoomManager();
	bool GenerateFloor(int = 5);	///<Generates a floor for the map. Takes an optional int (num rooms)
	std::vector<Room*> GetAllRooms() { return floorRooms; }
	void SetCurrentRoom(Room*);
	Room* GetCurrentRoom() { return currentRoom; }
	Vector2 GetRandomPos(Room*);	///<Gets a random position in a room (valid)
	float getTileSize() { return m_fTileSize; }
	float getMapSize() { return mapSize; }
	Vector2 getMapCenter() { return mapCenter; }	///<Gets the center of the map in world space (Well not really, more like the position of the center of the start room)

	Room*** m_roomMap = nullptr; ///< The level map.
	void MakeGraph();
	void printGraph(RoomNode* start);
	void printGraphDFS(RoomNode* node, unordered_set<RoomNode*>& visited);

private:
	float numRooms = 0;		///<Number of rooms on 
	float mapSize;
	float m_fTileSize = 0.0f; ///< Tile width and height.
	Room* generateRoom(Vector2 centerPos);	///<Basically makes a new room at the location and sets certain values
	Room* generateStartRoom();				///<Spawn the start room with its center pos being the middle of the screen.
	Room* generateHallway(Vector2 centerPos, hallwayType type);
	void onRoomEnter();		///<What should happen when a room is entered
	Room* currentRoom;		///<Whatever room the player is currently on
	std::vector<Room*> floorRooms;		///<All of the rooms in the floor the player is on
	Vector2 mapCenter;					///Center of the map in world space

};

