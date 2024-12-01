#include "Hallway.h"
#include "RoomManager.h"

Hallway::Hallway() : Room("") {

}

//Creates a path between two rooms and populates the m_chmap and size based off of that.
void Hallway::CreatePath(Vector2 pointOne, Room* roomOne, Vector2 pointTwo, Room* roomTwo) {
	float t = m_pRoomManager->getTileSize();

	//Get the start room
	Vector2 startPos = pointOne.x < pointTwo.x ? pointOne : pointTwo;
	Room* startRoom = pointOne.x < pointTwo.x ? roomOne : roomTwo;
	Vector2 endPos = startPos == pointOne ? pointTwo : pointTwo;
	Room* endRoom = startRoom == roomOne ? roomTwo : roomOne;

	//And we need to adjust where the actual hallway starts, by shifting the position


	//Calculate the width and height (its got to be more complicated than this)
	//Also get the center position for the hallway

	//Get the start position

	//Get the change in x and y needed 

	//Get the room edge and which direction it needs to go

	//Get the room edge and which direction it needs to come from (to pointTwo)

	//Walk along the path and construct the hallway
	//How to handle junctions? Idk man :(
}