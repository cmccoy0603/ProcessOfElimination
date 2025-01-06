#pragma once
#include "Common.h"
#include <Settings.h>
#include <Component.h>
#include <vector>
#include <stack>
#include "RoomNode.h"
#include "Hallway.h"
#include <unordered_set>
#include <unordered_map>
#include <map>
#include <tuple>
#include <utility>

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
	bool CreateRooms();		///<Creates rooms based off of the directed graph
	std::vector<Room*> GetAllRooms() { return floorRooms; }
	std::vector<Hallway*> GetAllHallways() { return floorHallways; }
	void SetCurrentRoom(Room*);
	Room* GetCurrentRoom() { return currentRoom; }
	Vector2 GetRandomPos(Room*);	///<Gets a random position in a room (valid)
	Vector2 GetRandomDoor(Room*);	///<Returns a random door from the rooms door list
	float getTileSize() { return m_fTileSize; }
	float getMapSize() { return mapSize; }
	Vector2 getMapCenter() { return mapCenter; }	///<Gets the center of the map in world space (Well not really, more like the position of the center of the start room)
	void OnRoomClear();				///<Called when a room is cleared

	Hallway* activePath = nullptr;
	Hallway* getPath(Vector2& pos);

	int currFloor;
	bool dogSpawnedOnFloor = false;

	//Stuff to handle changing of floors
	void startBoss();
	void finalizeBoss();
	void nextFloor();
	void finalizeFloor();

	void MakeGraph();
	void printGraph(RoomNode* start);
	void printGraphDFS(RoomNode* node, unordered_set<RoomNode*>& visited);

	float m_greatestX;
	float m_greatestY;
	float m_smallestX;
	float m_smallestY;

private:
	const float minRoomDistance = 192.0f;
	const float fitRoomDistance = 64.0f;
	const float maxRoomDistance = 1800.0f;
	int numRooms = 0;		///<Number of rooms on the map
	
	float mapSize;
	float m_fTileSize = 0.0f; ///< Tile width and height.
	unordered_set<RoomNode*> placedRooms;	///<Stores all of the nodes from the graph that have already been placed
	Room* generateStartRoom();				///<Spawn the start room with its center pos being the middle of the screen.
	Room* generateRoom(roomTypes type, Vector2& centerPos);
	Room* generateRoom(roomTypes type);
	void getFloorSize();	///<Get the floors size
	void onRoomEnter();		///<What should happen when a room is entered
	bool placeRoom(Room* source, RoomNode* destination);	///<Tries to place a destination room connected to the source room. Returns if it was successful
	bool fitRoom(Room* room, float& distance);		///<Attempts to fit a room into the map and returns the distance to the placed room
	bool fitRoomBFS(Room* room, float& distance);
	bool doesCollide(Room* room);	///<Sees if the given room collides with any other room placed
	Vector2 determineRoomPos(Room* source, Vector2 door, Room* destination);	///<Attempts to get the original center position of a room
	void createHallways();	///<Creates the hallways between rooms based off of the door connections
	Room* currentRoom;		///<Whatever room the player is currently on
	std::vector<Room*> floorRooms;		///<All of the rooms in the floor the player is on
	std::vector<Hallway*> floorHallways;	///<All of the hallways in the floor that the player is on
	map<RoomNode*, Room*> roomsToNodes;	///<A map that stores rooms as the key and their associated roomNode as the value
	Vector2 mapCenter;					///Center of the map in world space
	void printGraphFR(RoomNode* start);
	vector<RoomNode*>::iterator getRandomdDoor(vector<RoomNode*>& doorList, RoomNode* source);	///<Get a random index from the doorList thats not the source
	Vector2& getRandomDoor(vector<Vector2>& doors);

	vector<tuple<tuple<Room*, Vector2>, tuple<Room*, Vector2>>> doorConnections;	///<A list containing all door connections. As in what two positions a hallway should link up

	void findCycles(RoomNode* start, vector<vector<RoomNode*>>& cycles);	///<Find all the cycles in the roomNode map
	void dfsFindCycles(RoomNode* node, unordered_set<RoomNode*>& visited, stack<RoomNode*>& path, vector<vector<RoomNode*>>& cycles, unordered_set<string>& uniqueCycles);	///< The algorithm to find the cycles
	RoomNode* getHighestDegree(RoomNode* start);
	RoomNode* getHighestDegree(vector<RoomNode*> cycle);	///<Gets the node of the highest degree from a cycle
	void sortCycle(vector<RoomNode*>& cycle);	///<Sorts a cycle from max degree to smallest degree
	vector<vector<RoomNode*>> graphCycles;
	RoomNode* graphStart = nullptr;
	void deleteGraph(RoomNode* start, std::unordered_set<RoomNode*>& visited);
	void deleteGraph(RoomNode* start);

};

