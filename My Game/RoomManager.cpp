#include "RoomManager.h"
#include "Room.h"
#include "Player.h"
#include "TileManager.h"
#include <queue>
#include <stack>
#include "ObjectManager.h"
#include <Random.h>
#include <string>
#include <limits>
#include "box2d/box2d.h"

RoomManager::RoomManager(size_t tileSize) {
	m_fTileSize = (float)tileSize;
	currentRoom = nullptr;
}

RoomManager::~RoomManager() {
	for (Room* room : floorRooms) {
		delete room;
	}
	floorRooms.clear();
	graphCycles.clear();
	roomsToNodes.clear();
	deleteGraph(graphStart);
	graphCycles.clear();
}

void RoomManager::clear() {
	for (Room* room : floorRooms) {
		delete room;
	}
	floorRooms.clear();
	graphCycles.clear();
	roomsToNodes.clear();
	deleteGraph(graphStart);
	graphCycles.clear();
	graphStart = nullptr;
	currentRoom = nullptr;
}

//Generates the floor for the current floor. Should create a lot of rooms, put them in the room map, and then
//create the tile map based off of the room map (which is terrible). Yeah. Suffer
bool RoomManager::GenerateFloor() {
	//Generate the directed graph for the floor
	MakeGraph();
	printf("Num Rooms %i\n", numRooms);

	//Create the map based off of the RoomNode Graph. Yeah
	CreateRooms();

	//Update the dimensions of the floor
	getFloorSize();

	//Get the start room
	Room* start = roomsToNodes[graphStart];
	//Bail out if there is no start room. Shouldn't happen. Probably
	if (start == nullptr) {
		return false;
	}

	//Update the map center via the room bounds
	mapCenter.x = (m_greatestX - m_smallestX) / 2.0f;
	mapCenter.y = (m_greatestY - m_smallestY) / 2.0f;


	//Set the current room the player is in to the start room
	SetCurrentRoom(start);

	//Set the players position
	m_pPlayer->Teleport(start->centerPos);

	//Load the tile map
	m_pTileManager->LoadFloor();

	return true;
}

//This function does a lot of the heavy lifting of map generation. It is responsible to creating each room in the map and then calling place room to place them properly.
//It then has to call "make hallways" which is another pain in the ass.
void RoomManager::CreateRooms() {
	//A placed room unordered_set to keep track of the rooms. Clear the private member 
	placedRooms.clear();
	//Also some variables to be used later
	vector<RoomNode*> biggestCycle;
	RoomNode* highestDegreeNode;
	Room* biggestRoom;

	//Probably put this whole bit in a loop, keep getting cycles until all of the big ones are used up
	while (graphCycles.at(0).size() > 2) {
		//Get the biggest cycle
		biggestCycle = graphCycles.at(0);
		//print it out for now

		printf("Cycle of size %i: ", biggestCycle.size());
		for (RoomNode* node : biggestCycle) {
			printf("%c%i ", node->name, node->id);
		}
		printf("\n");

		sortCycle(biggestCycle);

		//Get the biggest node that hasn't been placed already?
		highestDegreeNode = biggestCycle.at(0);

		auto nodeIt = roomsToNodes.find(highestDegreeNode);

		
		//The node is already in the placed list...
		while(nodeIt != roomsToNodes.end()) {
			biggestCycle.erase(biggestCycle.begin());
			//All have been placed, so we can just get out
			if (biggestCycle.size() == 0) {
				highestDegreeNode = nullptr;
				break;
			}
			highestDegreeNode = biggestCycle.at(0);
			nodeIt = roomsToNodes.find(highestDegreeNode);
		}

		//If no node was found, break out of this while loop
		if (highestDegreeNode == nullptr) {
			break;
		}

		//Print it
		highestDegreeNode->print();

		//Place it using place room
		placeRoom(nullptr, highestDegreeNode);
		biggestRoom = roomsToNodes[highestDegreeNode];


		//Now we want to place the rest of the rooms in the cycle
		RoomNode* focusedNode = highestDegreeNode;
		Room* focusedRoom = biggestRoom;
		placedRooms.insert(highestDegreeNode);

		//Continue until the entire cycle is placed
		while (biggestCycle.size() != 0) {
			for (auto i = biggestCycle.begin(); i != biggestCycle.end(); i++) {
				RoomNode* node = (*i);
				//Checks to see if this node is connected to the focused node
				bool connectedToPlaced = std::find(focusedNode->directedRooms.begin(), focusedNode->directedRooms.end(), node) != focusedNode->directedRooms.end();
				//Check to see if the source node contains this node in its directed rooms, and if its not already placed
				if (connectedToPlaced && placedRooms.find(node) == placedRooms.end()) {
					//Try to place the room and if its placed, update stuff
					if (placeRoom(focusedRoom, node)) {
						placedRooms.insert(node);
					}
				}
			}
			//Probably update the focused node (could be done by just now deleting biggest cycle node and going to the next one
			biggestCycle.erase(biggestCycle.begin());
			
			//Get the next node to focus on
			//If the cycle is completely filled, just break out
			if (biggestCycle.size() == 0) {
				continue;
			}
			focusedNode = biggestCycle.at(0);
			//see if its actually been placed
			auto iter = roomsToNodes.find(focusedNode);
			//It has been made, so update the focused room
			if (iter != roomsToNodes.end()) {
				Room* focusedRoom = iter->second;
			}
			else {
				//The second highest degree node isn't made yet, so place it I guess
				printf("FRICK\n");
			}
		}

		//Erase the first element from the graph cycles
		graphCycles.erase(graphCycles.begin());
	}

	//Then place the rest of the rooms accordingly (should be easier when the cycles are handled)
	//For now just print out the nodes that haven't been placed yet
	unordered_set<RoomNode*> visited;
	queue<RoomNode*> toVisit;
	vector<RoomNode*> roomsToPlace;

	toVisit.push(graphStart);
	visited.insert(graphStart);

	while (!toVisit.empty()) {
		RoomNode* current = toVisit.front();
		toVisit.pop();

		if (placedRooms.find(current) == placedRooms.end()) {
			printf("Still need to place %i%c\n", current->id, current->name);
			roomsToPlace.push_back(current);
		}

		// Add unvisited connected nodes to the queue
		for (RoomNode* connectedNode : current->directedRooms) {
			if (visited.find(connectedNode) == visited.end()) {
				toVisit.push(connectedNode);
				visited.insert(connectedNode);
			}
		}
	}

	//Sort the nodes by degree (the idea is that we palce end rooms last, so we have less of a chance of messing something up. Like if two unplaced rooms are both normal, we want
	//to place the one that leads somewhere first, before we try to place the cap
	sortCycle(roomsToPlace);

	//Now go through them and call place
	for (RoomNode* node : roomsToPlace) {
		//Call place room with no direct source, we just kind of find it in the method itself
		if (placeRoom(nullptr, node)) {
			placedRooms.insert(node);
		}
	}
	//Now all rooms that need to be placed have been placed


	//Create the hallways
	createHallways();

	//Finalize all of the rooms
	for (Room* room : floorRooms) {
		room->FinalizeRoom();
	}

	//Profit?

















	/*
	//Get the room with the highest degree
	RoomNode* roomToStart = getHighestDegree(graphStart);
	printf("Room with the highest degree: ");
	roomToStart->print();
	printf("\n");

	//Now make it?
	

	//Just make the start room (change in the future)
	Room* startRoom = new Room("Media\\Maps\\rooms\\start_room.txt");

	//Now try to get the center position of the next room
	//Pick a random door from the biggestRoom
	Vector2 door = GetRandomDoor(biggestRoom);

	//Find which direction it is?
	roomEdges direction = biggestRoom->edgeMap[door];

	printf("Door with position X:%f Y:%f\n", door.x, door.y);

	float room2Width = (startRoom->m_rWidth / 2) * m_fTileSize;
	Vector2 startCenter = door;
	int offset = m_fTileSize * 6;

	switch (direction) {
		case roomEdges::TOP:
			startCenter.y += room2Width + offset;
			break;
		case roomEdges::RIGHT:
			startCenter.x += room2Width + offset;
			break;
		case roomEdges::LEFT:
			startCenter.x -= (room2Width + offset);
			break;
		case roomEdges::BOTTOM:
			startCenter.y -= (room2Width + offset);
			break;
		default:
			break;
	}

	startRoom->centerPos = startCenter;
	startRoom->FinalizeRoom();
	int numTries = 10;

	while((startRoom->GetDirectXBounds().Intersects(biggestRoom->GetDirectXBounds())) && numTries >= 0) {
		printf("Intersected\n");
		//Now try to get the center position of the next room
		//Pick a random door from the biggestRoom
		door = GetRandomDoor(biggestRoom);

		//Find which direction it is?
		direction = biggestRoom->edgeMap[door];


		room2Width = (startRoom->m_rWidth / 2) * m_fTileSize;
		startCenter = door;
		offset = m_fTileSize * 6;

		switch (direction) {
		case roomEdges::TOP:
			startCenter.y += room2Width + offset;
			break;
		case roomEdges::RIGHT:
			startCenter.x += room2Width + offset;
			break;
		case roomEdges::LEFT:
			startCenter.x -= room2Width + offset;
			break;
		case roomEdges::BOTTOM:
			startCenter.y -= room2Width + offset;
			break;
		default:
			break;
		}

		startRoom->centerPos = startCenter;
		startRoom->FinalizeRoom();
		numTries--;
	}

	floorRooms.push_back(startRoom);
	startRoom->type = graphStart->type;
	roomsToNodes.emplace(graphStart, startRoom);

	//Remove the door from the door list
	biggestRoom->RemoveDoorPosition(door);


	//Make another room inbetween the normal room and the boss room
	Room* secondRoom = new Room("Media\\Maps\\rooms\\normal_room.txt");

	//Now try to get the center position of the next room
	//Pick a random door from the biggestRoom
	door = GetRandomDoor(biggestRoom);

	//Find which direction it is?
	direction = biggestRoom->edgeMap[door];

	room2Width = (secondRoom->m_rWidth / 2) * m_fTileSize;
	startCenter = door;
	offset = m_fTileSize * 6;

	switch (direction) {
	case roomEdges::TOP:
		startCenter.y += room2Width + offset;
		break;
	case roomEdges::RIGHT:
		startCenter.x += room2Width + offset;
		break;
	case roomEdges::LEFT:
		startCenter.x -= (room2Width + offset);
		break;
	case roomEdges::BOTTOM:
		startCenter.y -= (room2Width + offset);
		break;
	default:
		break;
	}

	secondRoom->centerPos = startCenter;
	secondRoom->FinalizeRoom();
	numTries = 10;

	while ((secondRoom->GetDirectXBounds().Intersects(biggestRoom->GetDirectXBounds())) || (secondRoom->GetDirectXBounds().Intersects(startRoom->GetDirectXBounds())) && numTries >= 0) {
		printf("Intersected\n");
		//Now try to get the center position of the next room
		//Pick a random door from the biggestRoom
		door = GetRandomDoor(biggestRoom);

		//Find which direction it is?
		direction = biggestRoom->edgeMap[door];


		room2Width = (startRoom->m_rWidth / 2) * m_fTileSize;
		startCenter = door;
		offset = m_fTileSize * 6;

		switch (direction) {
		case roomEdges::TOP:
			startCenter.y += room2Width + offset;
			break;
		case roomEdges::RIGHT:
			startCenter.x += room2Width + offset;
			break;
		case roomEdges::LEFT:
			startCenter.x -= room2Width + offset;
			break;
		case roomEdges::BOTTOM:
			startCenter.y -= room2Width + offset;
			break;
		default:
			break;
		}

		secondRoom->centerPos = startCenter;
		secondRoom->FinalizeRoom();
		numTries--;
	}

	floorRooms.push_back(secondRoom);
	secondRoom->type = roomTypes::NORMAL;
	roomsToNodes.emplace(new RoomNode(roomTypes::NORMAL), secondRoom);

	//Remove the door from the door list
	biggestRoom->RemoveDoorPosition(door);

	//Now make the boss room
	//Just make the start room (change in the future)
	Room* bossRoom = new Room("Media\\Maps\\rooms\\normal_room.txt");

	//Now try to get the center position of the next room
	//Pick a random door from the biggestRoom
	door = GetRandomDoor(secondRoom);

	//Find which direction it is?
	direction = secondRoom->edgeMap[door];

	room2Width = (bossRoom->m_rWidth / 2) * m_fTileSize;
	Vector2 bossCenter = door;
	offset = m_fTileSize * 6;

	switch (direction) {
	case roomEdges::TOP:
		bossCenter.y += room2Width + offset;
		break;
	case roomEdges::RIGHT:
		bossCenter.x += room2Width + offset;
		break;
	case roomEdges::LEFT:
		bossCenter.x -= (room2Width + offset);
		break;
	case roomEdges::BOTTOM:
		bossCenter.y -= (room2Width + offset);
		break;
	default:
		break;
	}

	bossRoom->centerPos = bossCenter;
	bossRoom->FinalizeRoom();
	numTries = 10;

	while ((bossRoom->GetDirectXBounds().Intersects(biggestRoom->GetDirectXBounds())) || (bossRoom->GetDirectXBounds().Intersects(startRoom->GetDirectXBounds())) || (bossRoom->GetDirectXBounds().Intersects(secondRoom->GetDirectXBounds())) && numTries >= 0) {
		printf("Intersected\n");
		//Now try to get the center position of the next room
		//Pick a random door from the biggestRoom
		door = GetRandomDoor(secondRoom);

		//Find which direction it is?
		direction = secondRoom->edgeMap[door];

		room2Width = (bossRoom->m_rWidth / 2) * m_fTileSize;
		bossCenter = door;
		offset = m_fTileSize * 6;

		switch (direction) {
		case roomEdges::TOP:
			bossCenter.y += room2Width + offset;
			break;
		case roomEdges::RIGHT:
			bossCenter.x += room2Width + offset;
			break;
		case roomEdges::LEFT:
			bossCenter.x -= (room2Width + offset);
			break;
		case roomEdges::BOTTOM:
			bossCenter.y -= (room2Width + offset);
			break;
		default:
			break;
		}

		bossRoom->centerPos = bossCenter;
		bossRoom->FinalizeRoom();
		numTries--;
	}

	//Remove the door from the door list
	secondRoom->RemoveDoorPosition(door);

	//Now get another door to spawn the boss room

	//Put it into the list
	floorRooms.push_back(bossRoom);
	RoomNode* bossNode = new RoomNode(roomTypes::BOSS);
	bossRoom->type = bossNode->type;
	roomsToNodes.emplace(bossNode, bossRoom);
	*/
}

//A function thats used to place rooms and make sure they don't overlap. Stores the used door connection in the "Door connection" tuple
//This function will probably be... large
//Returns if the placement 
bool RoomManager::placeRoom(Room* source, RoomNode* destination) {
	Room* placed = generateRoom(destination->type);
	bool wasPlaced = true;
	Vector2 centerPos;
	//A list of all the doors placed. Gross.
	std::vector<std::tuple<tuple<Room*, Vector2>, tuple<Room*, Vector2>>> doorsPlaced;

	//Catalog all of the nodes that the node is adjacent to that are already placed
	vector<RoomNode*> attachedRooms;
	for (RoomNode* node : destination->directedRooms) {
		//The node has already been placed. So add it to the list
		if (placedRooms.find(node) != placedRooms.end()) {
			attachedRooms.push_back(node);
		}
	}

	//One condition is that we don't have a specific source
	if (source == nullptr) {
		//If no nodes have already been placed, put it anywhere I guess and don't really worry about it
		if (attachedRooms.size() == 0) {
			placed->centerPos = m_vWinCenter;
			wasPlaced = true;
		}
		//Otherwise we have to triangulate the best spot to put it and shift it around
		else {
			//Mind the midpoint for each point and ig guess the mid point
			Vector2 midpoint = Vector2::Zero;
			Vector2 roomCenter;
			for (RoomNode* node : attachedRooms) {
				midpoint += roomsToNodes[node]->centerPos;
			}
			midpoint *= (1.0 / attachedRooms.size());

			//Now get the door closest to the midpoint and triangulate that also
			placed->centerPos = midpoint;
			placed->UpdateBoundingBox();
			if (fitRoom(placed)) {
				wasPlaced = true;

				//Calculate the doors I guess?
				for (RoomNode* node : attachedRooms) {
					//Get the corresponding room
					Room* source = roomsToNodes[node];
					//Get the door positions for both rooms
					unique_ptr<Vector2> sourceDoor = source->getClosestDoor(placed->centerPos);
					unique_ptr<Vector2> destinationDoor = placed->getClosestDoor(*sourceDoor.get());
					//Add the doors placed to the tuple list. This is a monster
					doorsPlaced.push_back(
						std::make_tuple(
							std::make_tuple(source, *sourceDoor.get()),
							std::make_tuple(placed, *destinationDoor)
						)
					);

					//And now delete the door from the room list... I'm LOSING IT
					source->RemoveDoorPosition(*sourceDoor.get());
					placed->RemoveDoorPosition(*destinationDoor.get());
				}
			}

		}
	}
	//We do have a source node we're trying to fit it into
	else {
		//Only have one room to worry about
		if (attachedRooms.size() <= 1) {
			//Get the rooms center position
			Vector2 doorPos = GetRandomDoor(source);
			centerPos = determineRoomPos(source, doorPos, placed);
			placed->centerPos = centerPos;
			placed->UpdateBoundingBox();
			
			//We were able to fit the room
			if(fitRoom(placed)) {
				wasPlaced = true;
				unique_ptr<Vector2> destinationDoor = placed->getClosestDoor(doorPos);
				//Add the doors placed to the tuple list. This is a monster
				doorsPlaced.push_back(
					std::make_tuple(
						std::make_tuple(source, doorPos),
						std::make_tuple(placed, *destinationDoor)
					)
				);

				//And now delete the door from the room list... I'm LOSING IT
				source->RemoveDoorPosition(doorPos);
				placed->RemoveDoorPosition(*destinationDoor.get());
			}
			else {
				//AHHHHHHHHHHHHHHH. There are more rooms placed. So... uh... yeah

			}
		}
	}
	
	//The room was placed properly, so we're balling
	if (wasPlaced) {
		//TODO: Remove this condition checker. Should always be false if things are placed properly
		if (placed != nullptr) {
			placed->UpdateBoundingBox();
			floorRooms.push_back(placed);
		}
		
		roomsToNodes.emplace(destination, placed);

		//Now handle all the doors...
		for(std::tuple<tuple<Room*, Vector2>, tuple<Room*, Vector2>> doorTuple : doorsPlaced) {
			//Get the tuples
			tuple<Room*, Vector2> tupleOne = std::get<0>(doorTuple);
			tuple<Room*, Vector2> tupleTwo = std::get<1>(doorTuple);

			//Update the door connections vector. Dude why am I using tuples, what are these
			doorConnections.push_back(std::make_tuple(std::get<1>(tupleOne), std::get<1>(tupleTwo)));
		}
	}

	return wasPlaced;
}

//Attempts to fit in a room into the map
//Returns true if it was successful after some number of iterations, false if it couldn't (a signal to pick a new position)
bool RoomManager::fitRoom(Room* room) {
	//Check collision with other placed room and shift it around a little bit. Update its center pos
	//Get a reference to the rooms bounding box
	BoundingBox& aabb = room->GetDirectXBounds();

	Vector3 aabbMin;
	Vector3 aabbMax;

	Vector2 norm;
	float distance = 0;

	int i = 20;
	bool updated = false;

	//So clearly I need a way for there to be a perpindicular aabb for both directions it could be, and a normal aabb
	//Then find a way to basically send them off in their directions and wait for them to no longer collide. Basically.
	//but how exactly to do that is a mystery... Could just continue moving them until the don't overlap anymore.
	//and then basically suffer.

	while (!updated && i > 0) {
		updated = true;
		//Loop through each already placed room
		for (Room* room : floorRooms) {
			BoundingBox roomBound = room->GetDirectXBounds();
			//See if they actually overlap
			if (!aabb.Intersects(roomBound)) {
				continue;
			}
			updated = false;

			//One thing I don't really consider right now is that if a room is stuck inbetween two rooms horizontally, it never considers just going up vertically to escape the bounds
			//So I think I need to do a more specific checking for multiple collisions and then adjust accordingly. 
			//Its like giving it a physics shape and just kind of giving it an impulse in directions and seeing where it ends up
			//So maybe I should just do that? Give it an impulse in both x and y and stop it when it no longer collides
			//But specifically stop the x and y component of velocity when there is no more x or y overlap. I guess?

			aabbMin = aabb.Center - aabb.Extents;
			aabbMax = aabb.Center + aabb.Extents;

				
			distance = 0;

			//Find the overlap
			Vector3 roomMin = roomBound.Center - roomBound.Extents;
			Vector3 roomMax = roomBound.Center + roomBound.Extents;

			//Check for overlap in each axis
			float overlapX = std::fmin(aabbMax.x, roomMax.x) - std::max(aabbMin.x, roomMin.x);
			float overlapY = std::fmin(aabbMax.y, roomMax.y) - std::max(aabbMin.y, roomMin.y);

			//Determine the axis with the minimum overlap to resolve the collision
			if (overlapX < overlapY) {
				//Resolve along X-axis
				float moveX = (aabb.Center.x < roomBound.Center.x) ? -overlapX : overlapX;
				aabb.Center.x += moveX + m_fTileSize; // Add buffer space

				//After moving, check for collisions with all rooms again (to avoid ping ponging)
				for (Room* roomCheck : floorRooms) {
					//Skip checking self
					if (roomCheck == room) {
						continue;
					}

					BoundingBox checkAabb = roomCheck->GetDirectXBounds();
					//See if it overlaps with any other room
					if (aabb.Intersects(checkAabb)) {
						//If any overlap occurs, move along the perpendicular
						float moveY = (aabb.Center.y < checkAabb.Center.y) ? -overlapY : overlapY;
						aabb.Center.y += moveY + m_fTileSize;
					}
				}
			}
			else {
				//Resolve along Y-axis
				float moveY = (aabb.Center.y < roomBound.Center.y) ? -overlapY : overlapY;
				aabb.Center.y += moveY + m_fTileSize;

				//After moving, check for collisions with all rooms again
				for (Room* roomCheck : floorRooms) {
					if (roomCheck == room) {
						continue;
					}

					BoundingBox checkAabb = roomCheck->GetDirectXBounds();
					if (aabb.Intersects(checkAabb)) {
						//If any overlap occurs, move along the perpendicular
						float moveX = (aabb.Center.x < checkAabb.Center.x) ? -overlapX : overlapX;
						aabb.Center.x += moveX + m_fTileSize;
					}
				}
			}
		}
		i--;
	}

	//If i is still greater than 0 it was updated properly. Otherwise no such luck
	return updated;
	
}

//Attempts to find the center position of a to be placed room based off of a door and two rooms
Vector2 RoomManager::determineRoomPos(Room* source, Vector2 door, Room* destination) {
	//Now try to get the center position of the next room

	//Find which direction it is?
	roomEdges direction = source->edgeMap[door];

	//Get how wide the room is (pick the bigger number between its width and height
	float room2Width = std::fmax((destination->m_rWidth / 2) * m_fTileSize, (destination->m_rHeight / 2) * m_fTileSize);
	Vector2 roomCenter = door;
	float offsetAmt = room2Width + minRoomDistance;

	switch (direction) {
	case roomEdges::TOP:
		roomCenter.y += offsetAmt;
		break;
	case roomEdges::RIGHT:
		roomCenter.x += offsetAmt;
		break;
	case roomEdges::LEFT:
		roomCenter.x -= offsetAmt;
		break;
	case roomEdges::BOTTOM:
		roomCenter.y -= offsetAmt;
		break;
	default:
		break;
	}
	return roomCenter;
}

//This function attempts to make all of the hallways that connect two rooms
void RoomManager::createHallways() {

}

//This function returns the width and height of the floor (the size?)
void RoomManager::getFloorSize() {
	//Set the values we want to test against
	//Basically set them to some crazy values so they're guaranteed to be updated
	float greatestYPos = std::numeric_limits<float>().min();
	float greatestXPos = std::numeric_limits<float>().min();
	float smallestYPos = std::numeric_limits<float>().max();
	float smallestXPos = std::numeric_limits<float>().max();

	//Loop through every room in the floor map
	for (Room* room : floorRooms) {
		//Get the rooms points
		BoundingBox temp = room->GetDirectXBounds();
		Vector2 topLeftTemp = Vector2(temp.Center.x - temp.Extents.x, temp.Center.y + temp.Extents.y);
		Vector2 bottomRightTemp = Vector2(temp.Center.x + temp.Extents.x, temp.Center.y - temp.Extents.y);
		Vector2 topRightTemp = Vector2(bottomRightTemp.x, topLeftTemp.y);
		Vector2 bottomLeftTemp = Vector2(topLeftTemp.x, bottomRightTemp.y);
		//Now compare them to the values and set them.
		greatestYPos = greatestYPos > topRightTemp.y ? greatestYPos : topRightTemp.y;
		greatestXPos = greatestXPos > topRightTemp.x ? greatestXPos : topRightTemp.x;
		smallestYPos = smallestYPos < bottomLeftTemp.y ? smallestYPos : bottomLeftTemp.y;
		smallestXPos = smallestXPos < bottomLeftTemp.x ? smallestXPos : bottomLeftTemp.x;
	}

	//Update the room managers bounds. We access this later in tile manager
	m_greatestX = greatestXPos;
	m_greatestY = greatestYPos;
	m_smallestX = smallestXPos;
	m_smallestY = smallestYPos;
}

Room* RoomManager::generateStartRoom() {
	//Get the startroom
	Room* startRoom = new Room("Media\\Maps\\rooms\\large_room.txt");
	startRoom->centerPos = m_vWinCenter;
	startRoom->FinalizeRoom();

	for (Vector2 doorPos : startRoom->GetDoorPositions()) {
		m_pObjectManager->createPickup(eGameObjects::Battery, doorPos);
	}

	//Update some values
	currentRoom = startRoom;
	m_pPlayer->m_vPos = startRoom->centerPos;
	floorRooms.push_back(startRoom);

	return startRoom;

}

Room* RoomManager::generateRoom(roomTypes type, Vector2& pos) {
	Room* room;
	string textFile;
	switch (type) {
	case roomTypes::START:
		textFile = "Media\\Maps\\rooms\\start_room.txt";
		break;
	case roomTypes::NORMAL:
		textFile = "Media\\Maps\\rooms\\normal_room.txt";
		break;
	case roomTypes::LARGE:
		textFile = "Media\\Maps\\rooms\\large_room.txt";
		break;
	case roomTypes::BOSS:
		textFile = "Media\\Maps\\rooms\\normal_room.txt";
		break;
	default:
		break;

	}
	//Copy to a normal char*
	char* textCharArr = new char[textFile.size() + 1];
	std::strcpy(textCharArr, textFile.c_str());
	//Make the room and call some functions that must be called
	room = new Room(textCharArr);
	room->centerPos = pos;
	room->type = type;
	room->UpdateBoundingBox();
	//Clean up memory
	delete[] textCharArr;
	//Return the room
	return room;
}

//Generates a room of the given type. Should pick a base text file from the folder
Room* RoomManager::generateRoom(roomTypes type) {
	Room* room;
	string textFile;
	switch (type) {
	case roomTypes::START:
		textFile = "Media\\Maps\\rooms\\start_room.txt";
		break;
	case roomTypes::NORMAL:
		textFile = "Media\\Maps\\rooms\\normal_room.txt";
		break;
	case roomTypes::LARGE:
		textFile = "Media\\Maps\\rooms\\large_room.txt";
		break;
	case roomTypes::BOSS:
		textFile = "Media\\Maps\\rooms\\normal_room.txt";
		break;
	default:
		break;

	}
	//Copy to a normal char*
	char* textCharArr = new char[textFile.size() + 1];
	std::strcpy(textCharArr, textFile.c_str());
	//Make the room
	room = new Room(textCharArr);
	room->type = type;
	//Clean up memory
	delete[] textCharArr;
	//Return the room
	return room;
}

//Sets the current room the player is in
void RoomManager::SetCurrentRoom(Room* room) {
	//Exit the current room (call the function in case the room wants to do anything with that
	if (currentRoom != nullptr) {
		currentRoom->ExitRoom();
	}

	//Set the new current room
	currentRoom = room;
	//Call its on enter function
	onRoomEnter();
}

//Calls the enter room function (Should call to room to handle that stuff)
//Also is available to do anything if we want
void RoomManager::onRoomEnter() {
	currentRoom->EnterRoom();
}

Vector2 RoomManager::GetRandomDoor(Room* room) {

	int randomIndex = m_pRandom->randn(0, room->GetDoorPositions().size() - 1);
	return room->GetDoorPositions().at(randomIndex);
}

void RoomManager::OnRoomClear() {
	currentRoom->OpenUpFBI();
}


void RoomManager::MakeGraph() {
	//Start node
	RoomNode* start = new RoomNode(roomTypes::START);
	//Make the boss node
	RoomNode* boss = new RoomNode(roomTypes::BOSS);

	//Make one door that connects those two (doesn't even need to actually, because we know they're connected but whatever)
	//start->directedRooms.push_back(boss);
	vector<RoomNode*> openDoors;


	//Now put like 4-5 rooms in between
	RoomNode* nextRoom;
	RoomNode* head = start;
	RoomNode* prev = nullptr;
	int i = 0;
	int randCoinFlip = m_pRandom->randn(0, 1);
	int numLarge = 0;
	int numNorm = 0;
	//Loop!
	for (; i < 5; i++) {
		if (randCoinFlip == 0 || numLarge >= 3) {
			nextRoom = new RoomNode(roomTypes::NORMAL);
			numNorm++;
		}
		else {
			nextRoom = new RoomNode(roomTypes::LARGE);
			while (nextRoom->numAvailableDoors > 0) {
				openDoors.push_back(nextRoom);
				nextRoom->numAvailableDoors--;
			}
			numLarge++;
		}
		//If there are twice as many normal rooms as large, force a large room (and past the first 3 generated rooms
		if (i > 2 && numNorm > numLarge * 2) {
			randCoinFlip = 1;
		}
		else {
			randCoinFlip = m_pRandom->randn(0, 1);
		}
		
		nextRoom->id = i;
		//Insert 
		head->directedRooms.push_back(nextRoom);
		prev = head;
		head = nextRoom;
		//Also have it point to the node behind it, so we have double directions!
		if (prev != nullptr) {
			head->directedRooms.push_back(prev);
		}
	}
	head->directedRooms.push_back(boss);
	boss->directedRooms.push_back(head);

	//Now get all of the rooms that have yet to be fully fleshed out to list
	//Can either do a stack or a queue, I'm not sure which. But I guess a stack for now.
	int id = i;
	while (!openDoors.empty()) {
		//Get the top of the stack
		auto it = openDoors.begin();
		RoomNode* source = *it;
		//Pop off the first element, we don't like it
		openDoors.erase(it);
		//Check to see if it should make a new room
		int random = m_pRandom->randn(1, 100);	///< Random percentage
		auto randomDoorIndex = getRandomdDoor(openDoors, source);
		int neededChance;
		RoomNode* connectedRoom = nullptr;
		//See if the random door was actually found
		if (randomDoorIndex == openDoors.end()) {
			neededChance = 100 - (25 * source->depth);
		}
		else {
			connectedRoom = *randomDoorIndex;
			neededChance = 100 - (25 * source->depth) - (10 * connectedRoom->depth);
		}
		
		
		//Make a new room
		if (random <= neededChance) {
			RoomNode* newNode;
			//Should it be normal or big?
			int randomtwo = m_pRandom->randn(1, 100);
			//Make a normal room
			if (randomtwo < 80) {
				newNode = new RoomNode(roomTypes::NORMAL);
				newNode->id = id;
				newNode->depth = source->depth + 1;
				//openDoors.push_back(newNode);
				openDoors.insert(openDoors.begin(), newNode);
			}
			//Make a big room
			else {
				newNode = new RoomNode(roomTypes::LARGE);
				newNode->id = id;
				newNode->depth = source->depth + 1;
				//openDoors.push_back(newNode);
				//openDoors.push_back(newNode);
				while (newNode->numAvailableDoors > 0) {
					openDoors.insert(openDoors.begin(), newNode);
					newNode->numAvailableDoors--;
				}
			}
			//The source node points to this new node
			source->directedRooms.push_back(newNode);
			newNode->directedRooms.push_back(source);
			id++;
		}
		else {
			if (connectedRoom == nullptr) {
			}
			else {
			}
			
			//Don't really know how I want to choose between a dead end or a connection
			//So for now just flip a coin lmao
			int coinFlip = m_pRandom->randn(1,10);
			if (coinFlip < 5) {
				//Dead end
			}
			else {
				//Connection
				//Actually no connection whoopsies
				if (randomDoorIndex == openDoors.end()) {
					continue;
				}
				source->directedRooms.push_back(connectedRoom);
				connectedRoom->directedRooms.push_back(source);
				openDoors.erase(randomDoorIndex);
			}
		}
	}
	

	//Print out the graph
	//printGraph(start);
	printGraphFR(start);

	//And now print the cycles
	vector<vector<RoomNode*>> cycles;
	findCycles(start, cycles);

	//Print sorted cycles
	for (const auto& cycle : cycles) {
		printf("Cycle of size %i: ", cycle.size());
		for (RoomNode* node : cycle) {
			printf("%c%i ", node->name, node->id);
		}
		printf("\n");
	}

	graphStart = start;
	graphCycles = cycles;
}

void RoomManager::printGraphDFS(RoomNode* node, unordered_set<RoomNode*>& visited) {
	if (!node || visited.find(node) != visited.end()) {
		return; // Base case: null node or already visited
	}
	visited.insert(node); // Mark the current node as visited

	// Print current node's details
	printf("%c%i\n", node->name, node->id);

	// Recursively visit connected nodes
	for (RoomNode* connectedNode : node->directedRooms) {
		printGraphDFS(connectedNode, visited);
	}
}

void printGraphBFS(RoomNode* start) {
	if (!start) return;

	unordered_set<RoomNode*> visited; // Track visited nodes
	queue<RoomNode*> toVisit;         // Nodes to visit next

	toVisit.push(start);
	visited.insert(start);

	while (!toVisit.empty()) {
		RoomNode* current = toVisit.front();
		toVisit.pop();

		// Print current node's details
		printf("%c\n", current->name);

		// Add unvisited connected nodes to the queue
		for (RoomNode* connectedNode : current->directedRooms) {
			if (visited.find(connectedNode) == visited.end()) {
				toVisit.push(connectedNode);
				visited.insert(connectedNode);
			}
		}
	}
}

//Recursively print out each node and its children
void RoomManager::printGraph(RoomNode* head) {
	//Keep track of visited nodes to avoid infinite loops
	unordered_set<RoomNode*> visited;
	printGraphDFS(head, visited);
}

void RoomManager::printGraphFR(RoomNode* start) {
	unordered_set<RoomNode*> visited;
	queue<RoomNode*> toVisit;
	toVisit.push(start);
	visited.insert(start);

	while (!toVisit.empty()) {
		RoomNode* current = toVisit.front();
		toVisit.pop();
		numRooms += 1;

		// Print current node's details
		current->print();
		printf("\n");

		// Add unvisited connected nodes to the queue
		for (RoomNode* connectedNode : current->directedRooms) {
			if (visited.find(connectedNode) == visited.end()) {
				toVisit.push(connectedNode);
				visited.insert(connectedNode);
			}
		}
	}
}

RoomNode* RoomManager::getHighestDegree(RoomNode* start) {
	unordered_set<RoomNode*> visited;
	queue<RoomNode*> toVisit;
	int highest = 0;
	RoomNode* biggestDeg = nullptr;
	toVisit.push(start);
	visited.insert(start);

	while (!toVisit.empty()) {
		RoomNode* current = toVisit.front();
		toVisit.pop();

		if (current->directedRooms.size() > highest) {
			biggestDeg = current;
			highest = current->directedRooms.size();
		}

		// Add unvisited connected nodes to the queue
		for (RoomNode* connectedNode : current->directedRooms) {
			if (visited.find(connectedNode) == visited.end()) {
				toVisit.push(connectedNode);
				visited.insert(connectedNode);
			}
		}
	}
	return biggestDeg;
}

RoomNode* RoomManager::getHighestDegree(vector<RoomNode*> cycle) {
	int highest = 0;
	RoomNode* biggestDeg = nullptr;

	//loop through the list
	for(RoomNode* node : cycle) {
		//Check to see if it has more directed nodes then any other one
		if (highest < node->directedRooms.size()) {
			biggestDeg = node;
			highest = node->directedRooms.size();
		}
	}

	return biggestDeg;
}

//Sorts the cycle from max degree to smallest degree
void RoomManager::sortCycle(vector<RoomNode*>& cycle) {
	std::sort(cycle.begin(), cycle.end(), [](RoomNode* a, RoomNode* b) {
		return a->directedRooms.size() > b->directedRooms.size();
		});
}

//Returns a random index for a door from the list thats not of type source (if thats not possible return -1
vector<RoomNode*>::iterator RoomManager::getRandomdDoor(vector<RoomNode*>& doorList, RoomNode* source) {
	int randomChance;
	int shouldPick = 50;
	//Print the entire doorlist
	for (auto i = doorList.begin(); i != doorList.end(); i++) {
		//Shorthand
		RoomNode* temp = (*i);
		//Not the same room
		if (temp != source) {
			//Also check to see if the room doesn't already point to source?
			bool tempDoesNotPointToSource =
				std::find(temp->directedRooms.begin(), temp->directedRooms.end(), source) == temp->directedRooms.end();

			//Ensure source does not already point to temp
			bool sourceDoesNotPointToTemp =
				std::find(source->directedRooms.begin(), source->directedRooms.end(), temp) == source->directedRooms.end();

			//See if both are false (so we're all good to consider this room)
			if (tempDoesNotPointToSource && sourceDoesNotPointToTemp) {
				//Just do a random chance of picking that room. This makes it so it leans more to the front of the list though...
				randomChance = m_pRandom->randn(1, 100);
				if (randomChance < shouldPick) {
					return i;
				}
				shouldPick += 15;
			}
		}
	}
	return doorList.end();
}

//This function finds the cycles from the roomNode directed graph and updates the 2d vector
void RoomManager::findCycles(RoomNode* start, vector<vector<RoomNode*>>& cycles) {
	std::unordered_set<RoomNode*> visited;
	std::stack<RoomNode*> path;
	std::unordered_set<std::string> uniqueCycles; // Track unique cycles

	dfsFindCycles(start, visited, path, cycles, uniqueCycles);

	// Sort cycles by size (largest to smallest (and really we don't care about two cycles)
	std::sort(cycles.begin(), cycles.end(), [](const std::vector<RoomNode*>& a, const std::vector<RoomNode*>& b) {
		return a.size() > b.size();
		});
}

//This function is the actual algorithm for finding the cycles in the graph
//Uses a DFS to find them and search for a back node
void RoomManager::dfsFindCycles(RoomNode* node, unordered_set<RoomNode*>& visited, stack<RoomNode*>& path, vector<vector<RoomNode*>>& cycles, unordered_set<string>& uniqueCycles) {
	visited.insert(node);
	path.push(node);

	for (RoomNode* neighbor : node->directedRooms) {
		if (visited.find(neighbor) == visited.end()) {
			// Continue DFS if the neighbor hasn't been visited
			dfsFindCycles(neighbor, visited, path, cycles, uniqueCycles);
		}
		else {
			// Back edge found: check if neighbor is in the current path
			std::stack<RoomNode*> tempStack = path;
			std::vector<RoomNode*> cycle;
			bool inCycle = false;

			// Reconstruct the cycle
			while (!tempStack.empty()) {
				RoomNode* current = tempStack.top();
				tempStack.pop();
				cycle.push_back(current);

				if (current == neighbor) {
					inCycle = true;
					break;
				}
			}

			if (inCycle) {
				// Canonicalize cycle (sort nodes by ID or unique identifier)
				std::sort(cycle.begin(), cycle.end(), [](RoomNode* a, RoomNode* b) {
					return a->id < b->id;
					});

				// Create a unique string representation of the cycle
				std::string cycleKey;
				for (RoomNode* room : cycle) {
					cycleKey += std::to_string(room->id) + ",";
				}

				// Add to cycles if unique
				if (uniqueCycles.find(cycleKey) == uniqueCycles.end()) {
					cycles.push_back(cycle);
					uniqueCycles.insert(cycleKey);
				}
			}
		}
	}

	path.pop();
}

//This function recursively deletes room nodes. Yippee
void RoomManager::deleteGraph(RoomNode* node, std::unordered_set<RoomNode*>& visited) {
	//We dont want to revisit a node
	if (!node || visited.count(node)) {
		return;
	}

	//Mark it so we don't visit it again
	visited.insert(node);

	//Recursively delete all neighbors
	for (RoomNode* neighbor : node->directedRooms) {
		deleteGraph(neighbor, visited);
	}

	//Delete the current node
	delete node;
}

//Main function to delete the graph
void RoomManager::deleteGraph(RoomNode* startNode) {
	if (startNode == nullptr) {
		return;
	}
	std::unordered_set<RoomNode*> visited;
	deleteGraph(startNode, visited);
}