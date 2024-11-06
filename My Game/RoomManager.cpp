#include "RoomManager.h"
#include "Room.h"

RoomManager::RoomManager(size_t tileSize) {
	m_fTileSize = (float)tileSize;
}

//Generates the floor for the current floor. Should create a lot of rooms, put them in the room map, and then
//create the tile map based off of the room map (which is terrible). Yeah. Suffer
bool RoomManager::GenerateFloor(int* numRooms) {
	//Get a room
	//Add its bounding box to the room bounding boxes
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