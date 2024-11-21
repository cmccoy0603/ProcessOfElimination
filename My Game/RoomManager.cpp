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
	Room* start = getStartRoom();
	//Bail out if there is no start room. Shouldn't happen. Probably
	if (start == nullptr) {
		return false;
	}

	printf("MAP BOUNDS FOUND TO BE BOTTOM LEFT %f %f TOP RIGHT %f %f\n", m_smallestX, m_smallestY, m_greatestX, m_greatestY);

	//Update the map center via the room bounds
	mapCenter.x = (m_greatestX - m_smallestX) / 2.0f;
	mapCenter.y = (m_greatestY - m_smallestY) / 2.0f;

	printf("MAP CENTER FOUND TO BE X:%f Y:%f\n", mapCenter.x, mapCenter.y);

	//Set the current room the player is in to the start room
	SetCurrentRoom(start);
	//Set the players position
	m_pPlayer->m_vPos = start->centerPos;
	b2Vec2 b2Pos = { start->centerPos.x, start->centerPos.y };
	b2Rot rot = b2Body_GetRotation(m_pPlayer->bodyId);
	b2Body_SetTransform(m_pPlayer->bodyId, b2Pos, rot);

	//Load the tile map
	m_pTileManager->LoadFloor();

	return true;
}

void RoomManager::CreateRooms() {
	//Get the room with the highest degree
	RoomNode* roomToStart = getHighestDegree(graphStart);
	printf("Room with the highest degree: ");
	roomToStart->print();
	printf("\n");

	//Now make it?
	//I guess just attempt to plug in everything else
	Room* biggestRoom = generateRoom(roomTypes::NORMAL, m_vWinCenter);
	biggestRoom->type = roomToStart->type;
	//Put it in the map and the list
	roomsToNodes.emplace(biggestRoom, roomToStart);
	floorRooms.push_back(biggestRoom);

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
	startRoom->MakeBoundingBoxes();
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
		startRoom->MakeBoundingBoxes();
		numTries--;
	}

	floorRooms.push_back(startRoom);
	startRoom->type = graphStart->type;
	roomsToNodes.emplace(startRoom, graphStart);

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
	secondRoom->MakeBoundingBoxes();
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
		secondRoom->MakeBoundingBoxes();
		numTries--;
	}

	floorRooms.push_back(secondRoom);
	secondRoom->type = roomTypes::NORMAL;
	roomsToNodes.emplace(secondRoom, new RoomNode(roomTypes::NORMAL));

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
	bossRoom->MakeBoundingBoxes();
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
		bossRoom->MakeBoundingBoxes();
		numTries--;
	}

	//Remove the door from the door list
	secondRoom->RemoveDoorPosition(door);

	//Now get another door to spawn the boss room

	//Put it into the list
	floorRooms.push_back(bossRoom);
	RoomNode* bossNode = new RoomNode(roomTypes::BOSS);
	bossRoom->type = bossNode->type;
	roomsToNodes.emplace(bossRoom, bossNode);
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
	startRoom->MakeBoundingBoxes();

	for (Vector2 doorPos : startRoom->GetDoorPositions()) {
		m_pObjectManager->createPickup(eGameObjects::Battery, doorPos);
	}

	//Update some values
	currentRoom = startRoom;
	m_pPlayer->m_vPos = startRoom->centerPos;
	floorRooms.push_back(startRoom);

	return startRoom;

}

Room* RoomManager::getStartRoom() {
	for (auto i = roomsToNodes.begin(); i != roomsToNodes.end(); i++) {
		RoomNode* temp = (*i).second;
		if (temp->type == roomTypes::START) {
			return (*i).first;
		}
	}
	return nullptr;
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
	room->MakeBoundingBoxes();
	//Clean up memory
	delete[] textCharArr;
	//Return the room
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

Vector2 RoomManager::GetRandomDoor(Room* room) {
	int randomIndex = m_pRandom->randn(0, room->GetDoorPositions().size() - 1);
	return room->GetDoorPositions().at(randomIndex);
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