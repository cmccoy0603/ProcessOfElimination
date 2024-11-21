#pragma once
#include "Common.h"
#include <Settings.h>
#include <Component.h>
#include <vector>
#include <stack>
#include "RoomNode.h"
#include <unordered_set>
#include <unordered_map>
#include <map>

class Room;

class RoomManager :
	public CCommon,
	public LComponent,
	public LSettings
{
public:
	RoomManager(size_t tileSize);
	~RoomManager();
	void clear();
	bool GenerateFloor();	///<Generates a floor for the map. Takes an optional int (num rooms)
	void CreateRooms();		///<Creates rooms based off of the directed graph
	std::vector<Room*> GetAllRooms() { return floorRooms; }
	void SetCurrentRoom(Room*);
	Room* GetCurrentRoom() { return currentRoom; }
	Vector2 GetRandomPos(Room*);	///<Gets a random position in a room (valid)
	Vector2 GetRandomDoor(Room*);	///<Returns a random door from the rooms door list
	float getTileSize() { return m_fTileSize; }
	float getMapSize() { return mapSize; }
	Vector2 getMapCenter() { return mapCenter; }	///<Gets the center of the map in world space (Well not really, more like the position of the center of the start room)

	void MakeGraph();
	void printGraph(RoomNode* start);
	void printGraphDFS(RoomNode* node, unordered_set<RoomNode*>& visited);

	float m_greatestX;
	float m_greatestY;
	float m_smallestX;
	float m_smallestY;

private:
	int numRooms = 0;		///<Number of rooms on the map
	float mapSize;
	float m_fTileSize = 0.0f; ///< Tile width and height.
	Room* generateStartRoom();				///<Spawn the start room with its center pos being the middle of the screen.
	Room* generateRoom(roomTypes type, Vector2& centerPos);
	Room* getStartRoom();
	void getFloorSize();	///<Get the floors size
	void onRoomEnter();		///<What should happen when a room is entered
	Room* currentRoom;		///<Whatever room the player is currently on
	std::vector<Room*> floorRooms;		///<All of the rooms in the floor the player is on
	map<Room*, RoomNode*> roomsToNodes;	///<A map that stores rooms as the key and their associated roomNode as the value
	Vector2 mapCenter;					///Center of the map in world space
	void printGraphFR(RoomNode* start);
	vector<RoomNode*>::iterator getRandomdDoor(vector<RoomNode*>& doorList, RoomNode* source);	///<Get a random index from the doorList thats not the source

	void findCycles(RoomNode* start, vector<vector<RoomNode*>>& cycles);	///<Find all the cycles in the roomNode map
	void dfsFindCycles(RoomNode* node, unordered_set<RoomNode*>& visited, stack<RoomNode*>& path, vector<vector<RoomNode*>>& cycles, unordered_set<string>& uniqueCycles);	///< The algorithm to find the cycles
	RoomNode* getHighestDegree(RoomNode* start);
	vector<vector<RoomNode*>> graphCycles;
	RoomNode* graphStart = nullptr;
	void deleteGraph(RoomNode* start, std::unordered_set<RoomNode*>& visited);
	void deleteGraph(RoomNode* start);

};

