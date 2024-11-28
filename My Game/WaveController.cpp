#include "WaveController.h"
#include "AbstractEnemy.h"
#include "ObjectManager.h"
#include "TestEnemy.h"
#include "Common.h"
#include "Settings.h"
#include "Game.h"
#include "GameDefines.h"
#include "Component.h"
#include "Random.h"
#include "TileManager.h"
#include "RoomManager.h"
#include "Room.h"

WaveController::WaveController() {
	int waveNumber = 0;
	int enemyCount = 0;
}

eGameObjects WaveController::getRandomEnemy() {
	enemyType = m_pRandom->randn(0,2);
	switch (enemyType) {
	case 0:
		return eGameObjects::Enemy1;
		break;
	case 1:
		return eGameObjects::Enemy2;
		break;
	case 2:
		return eGameObjects::MachineGunner;
		break;
	}
	


}

//Should get called by each room. Spawns a number of waves in the room for the player to fight
void WaveController::startWave(int numWaves) {
	printf("Starting %i waves!\n", numWaves);
	//If a wave starts, the players energy needs to go to max. Surely
	m_pPlayer->rechargeEnergy();

	//Set up the stuff for the waves to spawn
	currWave = numWaves;
	waveActive = true;
	//Spawn the first one
	waveSpawn();
}

void WaveController::startBoss(eGameObjects type, Vector2& pos) {
	m_pObjectManager->create(eGameObjects::Rat_Boss, pos);
	bossCount++;
	bossActive = true;
}

void WaveController::waveSpawn() {
	currWave--;
	if (!waveActive) {
		return;
	}
	if (currWave == 0) {
		printf("The room is over\n");
		waveActive = false;
		//Tell the room manager that its all over
	}

	Vector2* barrelPos = m_pRoomManager->GetCurrentRoom()->getFloorPos();
	if (barrelPos != nullptr) {
		m_pObjectManager->create(eGameObjects::ExplosiveBarrel, *(barrelPos));
	}
	

	for (int i = 0; i < m_pRandom->randn(5, 9); i++) {
		Vector2* pos = m_pRoomManager->GetCurrentRoom()->getFloorPos();
		if (pos == nullptr) {
			continue;
		}
		m_pObjectManager->create(getRandomEnemy(), *(pos));
		enemyCount++;
	}
	
}

//Gets called when an enemy gets killed
void WaveController::enemyDeath() {
	enemyCount--;
	printf("Enemy died! Now we have %i enemies remaining\n", enemyCount);
	if (enemyCount <= 0) {
		waveSpawn();
	}
}

void WaveController::bossDeath() {
	bossCount--;
	if (bossCount <= 0) {
		SetGameState(GameState::Victory);
		printf("Floor over, lets wrap it up folks\n");
	}
}