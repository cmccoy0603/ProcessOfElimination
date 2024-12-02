#pragma once
#include "Common.h"
#include "GameDefines.h"
#include "Room.h"

class Hallway : public CCommon
{
public:
    Hallway();
    void CreatePath(Vector2 posOne, Room* roomOne, Vector2 posTwo, Room* roomTwo); ///<Create the hallway path between two points
};

