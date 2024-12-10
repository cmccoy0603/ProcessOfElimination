#pragma once
#include <vector>
#include "Common.h"
#include <Component.h>
#include <Settings.h>
#include <map>
#include <tuple>
#include "Chest.h"
#include "Shop.h"
#include "PathSensor.h"

class Room :
	public CCommon,
	public LComponent,
	public LSettings
{
private:
	bool isActive = false;
	bool visited = false;
	float tileSize;
	char* fileName;

	void MakeBoundingBoxes(); ///< Make bounding boxes for walls
	void MakeRoom();
	void MakeWalls();
	void UpdateDoorPositions();
	
	void DecorateRoom();	///<This function does the fun task of decorating the room with obstacles and the like (like walls)
	void Lockdown();		///<This function locks all of the doors so the player can't leave the room
	void MakeObstacles(int);	///<This function makes additional walls/obstacles in the room, by doing a BFS
	void Goop(int);			///<This function makes goop (a hazard in the room). "Goop time" - Morbius
	void MakeGoop();
	void BarrelTime(int numBarrels);
	bool closeToDoor(int i, int j);

	tuple<int, int> getFloorIndex();	///<This function returns the index of a valid floor location
	vector<PathSensor*> roomSensors;

	Chest* roomChest;
	Shop* roomShop;
	bool firstPass = true;

	std::vector<BoundingBox> m_vecWalls; ///< Bounding boxes for the walls
	std::vector<BoundingBox> m_vecGoop;
	std::vector<Vector2> doorPositions;			///<The world position of the center of each door
	std::vector<b2BodyId> placedDoors;			///<A vector containing all of the placed doors physics Id
	BoundingBox m_aAbb;	///<The rooms bounding box but directX
	BoundingBox place_maAbb;	///<The bounding box to be used when trying to place rooms

protected:
	virtual void MakeDoors();
	std::vector<Vector2> possibleDoorPositions;	///<The remaining doords that can be assigned to rooms
	std::map<tuple<int, int>, roomEdges> usedDoors;			///<The map that contains all of the used ddoor ways. So they can be "blocked" during the wave
public:
	Room(char*);
	virtual ~Room();
	size_t m_rWidth;	///<The width of the room (in tiles not pixels)
	size_t m_rHeight;	///<The height of the room in tiles

	roomTypes type;


	Vector2* getFloorPos();    ///< Randomly gets a valid floor location
	Vector2* getFloorPosEnemy();    ///< Randomly gets a valid floor location atleast 2 tiles away from the player
	Vector2* getWorldCoord(int row, int column); ///<Convert map coodrdinate to world position

	BoundingBox GetDirectXBounds() { return m_aAbb; }
	BoundingBox GetPlacementBounds() { return place_maAbb; }

	Vector2 topLeft;	///<Top left of the room in world space
	Vector2 centerPos;	///<Center of the room in world space

	unique_ptr<Vector2> getClosestDoor(Vector2 pos);

	char** m_chMap = nullptr; ///< The character tile map of the room
	std::vector<Vector2>& GetDoorPositions() { return possibleDoorPositions; }
	std::vector<b2BodyId> wallIds;
	void RemoveDoorPosition(Vector2 pos);
	std::map<Vector2, roomEdges> edgeMap;	///<Maps each door to what type of edge of the room its on
	std::map<Vector2, tuple<int, int>> doorToCoord;	///<Maps the doors center position to what map tile it is

	void EnterRoom();	///<What happens when a playwer enters the room
	void ExitRoom();	///<What happens when a player exits the room
	void UpdateBoundingBox();	///<Updates the rooms m_aAbb
	virtual void FinalizeRoom();		///<Finalizes the room
	void OpenUpFBI();		///<This function opens the doors so the player can leave the room
	
	void DrawBoundingBoxes();

	void Draw(eSprite); ///< Draw the map with a given tile.

	void PrintMap();
};

