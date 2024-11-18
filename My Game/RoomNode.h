#pragma once
#include <list>
#include "Common.h"

using namespace std;

class RoomNode : public CCommon
{
public:
	RoomNode(roomTypes type);
	list<RoomNode*> directedRooms;
	//vector<Door*> doors;
	int numAvailableDoors;
	char name;
	roomTypes type;
	int depth;
};

