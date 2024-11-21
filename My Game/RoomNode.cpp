#include "RoomNode.h"
#include <Random.h>

RoomNode::RoomNode(roomTypes type) {
	this->type = type;
	depth = 0;
	switch (type) {
		case roomTypes::START:
			//numAvailableDoors = 1;
			name = 'S';
			break;
		case roomTypes::NORMAL:
			//numAvailableDoors = 2;
			name = 'N';
			break;
		case roomTypes::LARGE:
			numAvailableDoors = m_pRandom->randn(2, 3);
			name = 'L';
			break;
		case roomTypes::BOSS:
			//numAvailableDoors = 1;
			name = 'B';
			break;
		default:
			break;
	}
}

void RoomNode::print() {
	printf("%c%i\n", name, id);
	printf("Adjacent Rooms: ");
	for (RoomNode* node : directedRooms) {
		printf("%c%i ", node->name, node->id);
	}
	printf("\n");
}