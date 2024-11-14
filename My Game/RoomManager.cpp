#include "RoomManager.h"
#include "Room.h"
#include "Player.h"
#include "TileManager.h"

RoomManager::RoomManager(size_t tileSize) {
	m_fTileSize = (float)tileSize;
}

RoomManager::~RoomManager() {
	for (size_t i = 0; i < numRooms; i++) {
		delete[] m_roomMap[i];
	}
	delete[] m_roomMap;
}

//Generates the floor for the current floor. Should create a lot of rooms, put them in the room map, and then
//create the tile map based off of the room map (which is terrible). Yeah. Suffer
bool RoomManager::GenerateFloor(int rooms) {
	numRooms = rooms;
	
	//Initialize the room map
	//Need to account for hallway rooms
	mapSize = 2 * numRooms - 1;
	//allocate space for the map 
	//Makes a room that is numRooms x numRooms (so even if all of the rooms were in one direction, it'd be chill
	m_roomMap = new Room**[mapSize];
	//Fill in every cell with a nullptr
	for (size_t i = 0; i < mapSize; i++) {
		m_roomMap[i] = new Room * [mapSize];
		for (size_t j = 0; j < mapSize; j++) {
			m_roomMap[i][j] = nullptr;
		}
	}


	//Make the starting room
	Room* start = generateStartRoom();
	//Place it in the center pos
	int centerIndex = numRooms / 2;
	m_roomMap[centerIndex][centerIndex] = start;

	mapCenter = start->centerPos;
	SetCurrentRoom(start);
	//Get a room


	//Load the tile map
	m_pTileManager->LoadFloor();

	return true;
}

Room* RoomManager::generateRoom(Vector2 centerPos) {
	//Get a random room (haha no)
	//For now all rooms are just room.
	Room* room = new Room("Media\\Maps\\rooms\\room.txt");
	room->centerPos = centerPos;
	room->MakeBoundingBoxes();

	return room;

}

Room* RoomManager::generateStartRoom() {
	//Get the startroom
	Room* startRoom = new Room("Media\\Maps\\rooms\\start_room.txt");
	startRoom->centerPos = m_vWinCenter;
	startRoom->MakeBoundingBoxes();

	//Update some values
	currentRoom = startRoom;
	m_pPlayer->m_vPos = startRoom->centerPos;
	floorRooms.push_back(startRoom);

	return startRoom;

}

Room* RoomManager::generateHallway(Vector2 centerPos, hallwayType type) {
	Room* room;
	switch (type) {
		case hallwayType::HORIZONTAL:
			room = new Room("Media\\Maps\\hallways\\hallway_horz.txt");
			break;
		case hallwayType::VERTICAL:
			room = new Room("Media\\Maps\\hallways\\hallway_vert.txt");
			break;
	}
	//Update its center position so it can calculate bounding boxes appropriately
	room->centerPos = centerPos;
	//Make the room bounding boxes
	room->MakeBoundingBoxes();

	return room;

}

//Sets the current room the player is in
void RoomManager::SetCurrentRoom(Room* room) {
	printf("Setting current room\n");
	currentRoom = room;
	onRoomEnter();
}

//Calls the enter room function (Should call to room to handle that stuff)
void RoomManager::onRoomEnter() {
	currentRoom->EnterRoom();
}