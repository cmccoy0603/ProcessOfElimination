#include "RoomManager.h"
#include "Room.h"
#include "Player.h"
#include "TileManager.h"
#include <queue>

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
	MakeGraph();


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

void RoomManager::MakeGraph() {
	//Start node
	RoomNode* start = new RoomNode(roomTypes::START);
	//Make the boss node
	RoomNode* boss = new RoomNode(roomTypes::BOSS);

	//Make one door that connects those two (doesn't even need to actually, because we know they're connected but whatever)
	//start->directedRooms.push_back(boss);

	//Now put like 4-5 rooms in between
	RoomNode* nextRoom;
	RoomNode* head = start;
	RoomNode* prev = nullptr;
	for (int i = 0; i < 5; i++) {
		if (i % 2 == 0) {
			nextRoom = new RoomNode(roomTypes::NORMAL);
		}
		else {
			nextRoom = new RoomNode(roomTypes::LARGE);
		}
		//Insert 
		head->directedRooms.push_back(nextRoom);
		prev = head;
		head = nextRoom;
	}
	head->directedRooms.push_back(boss);

	//Print out the graph
	printGraph(start);
}

void RoomManager::printGraphDFS(RoomNode* node, unordered_set<RoomNode*>& visited) {
	if (!node || visited.find(node) != visited.end()) {
		return; // Base case: null node or already visited
	}
	visited.insert(node); // Mark the current node as visited

	// Print current node's details
	printf("%c\n", node->name);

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