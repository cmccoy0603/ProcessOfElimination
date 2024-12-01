#pragma once
#include "Room.h"
class Hallway :
    public Room
{
public:
    Hallway();
    void CreatePath(Vector2 posOne, Room* roomOne, Vector2 posTwo, Room* roomTwo); ///<Create the hallway path between two points
};

