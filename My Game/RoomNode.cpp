#include "RoomNode.h"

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
			numAvailableDoors = 2;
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