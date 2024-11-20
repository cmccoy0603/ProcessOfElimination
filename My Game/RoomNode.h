#pragma once
#include <list>
#include "Common.h"
#include <Component.h>

using namespace std;

class RoomNode : public CCommon, public LComponent
{
public:
	RoomNode(roomTypes type);
	list<RoomNode*> directedRooms;
	//vector<Door*> doors;
	int numAvailableDoors;
	char name;
	int id = -1;
	roomTypes type;
	int depth;
	void print();
};

