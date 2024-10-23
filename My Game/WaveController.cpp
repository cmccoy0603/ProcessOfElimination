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

void WaveController::spawnEnemies() {
	waveNumber++;
	for (int i = 0; i < waveNumber / 3; i++) {
		m_pObjectManager->create(eGameObjects::Enemy2, Vector2(m_pRandom->randn(0, m_nWinWidth), m_pRandom->randn(0, m_nWinHeight)));
	}
	for (int i = 0; i < waveNumber / 2; i++) {
		m_pObjectManager->create(eGameObjects::Enemy1, Vector2(m_pRandom->randn(0, m_nWinWidth), m_pRandom->randn(0, m_nWinHeight)));
	}

}

WaveController::WaveController(int waveNumber, int enemyCount)
	: waveNumber(waveNumber), enemyCount(enemyCount)
{
}
