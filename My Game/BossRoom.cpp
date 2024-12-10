#include "BossRoom.h"

BossRoom::BossRoom(char* file, eGameObjects bossType) : Room(file) {
    type = roomTypes::BOSS_ROOM;
    this->bossType = bossType;
}

void BossRoom::FinalizeRoom() {
	Room::FinalizeRoom();

    Vector2 exitTeleporterLoc;

	//Also find the player position :)
	for (int i = 0; i < m_rHeight; i++) {
		for (int j = 0; j < m_rWidth; j++) {
			//We've found it
			if (m_chMap[i][j] == 'P') {
				playerSpawnPos = *getWorldCoord(i, j);
				m_chMap[i][j] = 'F';
			}
            if (m_chMap[i][j] == 'T') {
                exitTeleporterLoc = *getWorldCoord(i, j);
                m_chMap[i][j] = 'F';
            }
            if (m_chMap[i][j] == 'B') {
                bossSpawnPos = *getWorldCoord(i, j);
                m_chMap[i][j] = 'F';
            }
		}
	}

    //Spawn the exit teleporter
    m_pObjectManager->create(eGameObjects::FloorTeleporter, exitTeleporterLoc);
}

void BossRoom::MakeDoors() {
    //Since the boss room has slightly different logic, we just make all the "unused doors" into used doors
    //This allows the lockdown to work properly
    for (Vector2 doorLeft : possibleDoorPositions) {
        //And see if its a top or right door
        roomEdges edge = edgeMap[doorLeft];
        //Also get the map coord for the door
        tuple<int, int> mapCoords = doorToCoord[doorLeft];

        usedDoors.emplace(mapCoords, edge);
    }

}