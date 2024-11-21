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
	bool waveActive = false;
	void waveSpawn();

public:
	int enemyCount = 0;
	WaveController();
	void startWave(int numWaves);
	eGameObjects getRandomEnemy();
	void enemyDeath();
};

