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

void WaveController::spawnEnemies() {
	waveNumber++;
	waveNumber = std::min(7, waveNumber);
	for (int i = 0; i < waveNumber; i++) {
		m_pObjectManager->create(getRandomEnemy(), Vector2(m_pRandom->randn(0, m_nWinWidth), m_pRandom->randn(0, m_nWinHeight)));
		enemyCount++;
	}
}


void WaveController::enemyDeath()
{
	enemyCount--;
}

void WaveController::move() {
	if (enemyCount == 0)
		spawnEnemies();
}