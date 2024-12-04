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
#include <unordered_map>
#include "Room.h"

class WaveController :
	public LSettings,
	public LComponent,
	public CCommon {
private:
	int enemyType;
	int currWave;
	int numRoomsExplored = 0;
	int bossCount = 0;
	int waveCost;
	bool waveActive = false;
	bool bossActive = false;

	difficultyLevel level = difficultyLevel::EASY;

	std::unordered_map<eGameObjects, int> enemyPriceMap;
	std::unordered_map<eGameObjects, int> easyWeights;
	std::unordered_map<eGameObjects, int> normalWeights;

	float getWaveChance();

	std::vector<eGameObjects> enemiesToSpawn();
	eGameObjects weightedRandomEnemy();

	void initializeMap();
	void waveSpawn();

public:
	int enemyCount = 0;
	WaveController();
	void clear();
	void startBoss(eGameObjects type, Vector2& pos);
	void startWave(Room* room);
	eGameObjects getRandomEnemy();
	void enemyDeath();
	void bossDeath();

	void Reset() {
		currWave = 0;    // Reset wave number to start from the beginning
		waveActive = false;
		enemyCount = 0;    // Reset enemy count
	}
};

