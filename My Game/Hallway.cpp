#include "Hallway.h"
#include "RoomManager.h"
#include "Renderer.h"


Hallway::Hallway() {

}

//Creates a path between two rooms and populates the m_chmap and size based off of that.
void Hallway::CreatePath(Vector2 posOne, Room* roomOne, Vector2 posTwo, Room* roomTwo) {
	float w, h;
	m_pRenderer->GetSize((UINT)eSprite::HallwayTile, w, h);

	float t = std::fmax(w, h);

	//Get the start room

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