#pragma once
#include "Room.h"
class BossRoom :
    public Room
{
public:
    BossRoom(char*, eGameObjects bossType);
    void FinalizeRoom();
    Vector2 playerSpawnPos;
    eGameObjects bossType;
    Vector2 bossSpawnPos;
protected:
    void MakeDoors();
};

