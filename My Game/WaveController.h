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
	int waveNumber = 0;
	int enemyType;

public:
	int enemyCount = 0;
	WaveController();
	void spawnEnemies();
	eGameObjects getRandomEnemy();
	void move();
	void enemyDeath();
};

