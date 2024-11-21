#pragma once
#include "AbstractEnemy.h"
#include "ObjectManager.h"
#include "TestEnemy.h"
#include "Common.h"
#include "Settings.h"
#include "Game.h"
#include "GameDefines.h"
#include "Component.h"
#include "Random.h"


class WaveController :
	public LSettings,
	public LComponent,
	public CCommon {
private:
	int enemyType;
	int currWave;
	int bossCount = 0;
	bool waveActive = false;
	bool bossActive = false;
	void waveSpawn();

public:
	int enemyCount = 0;
	WaveController();
	void startBoss(eGameObjects type, Vector2& pos);
	void startWave(int numWaves);
	eGameObjects getRandomEnemy();
	void enemyDeath();
	void bossDeath();

	void Reset() {
		currWave = 0;    // Reset wave number to start from the beginning
		waveActive = false;
		enemyCount = 0;    // Reset enemy count
	}
};

