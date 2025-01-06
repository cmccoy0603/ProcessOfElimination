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
#include <Sound.h>

WaveController::WaveController() {
	enemyCount = 0;
	numRoomsExplored = 0;
	initializeMap();
}

void WaveController::clear() {
	numRoomsExplored = 0;
	enemyCount = 0;
}

void WaveController::initializeMap() {
	enemyPriceMap.emplace(eGameObjects::SnakeEnemy, 20);
	enemyPriceMap.emplace(eGameObjects::SniperEnemy, 15);
	enemyPriceMap.emplace(eGameObjects::MachineGunner, 15);
	enemyPriceMap.emplace(eGameObjects::Roach, 5);
	enemyPriceMap.emplace(eGameObjects::Rat, 10);
	enemyPriceMap.emplace(eGameObjects::Bird, 45);
	enemyPriceMap.emplace(eGameObjects::RadFrog, 15);

	easyWeights.emplace(eGameObjects::Roach, 60);
	easyWeights.emplace(eGameObjects::Rat, 45);

	normalWeights.emplace(eGameObjects::SnakeEnemy, 15);
	normalWeights.emplace(eGameObjects::SniperEnemy, 15);
	normalWeights.emplace(eGameObjects::MachineGunner, 10);
	normalWeights.emplace(eGameObjects::Roach, 20);
	normalWeights.emplace(eGameObjects::Rat, 35);

	hardWeights.emplace(eGameObjects::SnakeEnemy, 25);
	hardWeights.emplace(eGameObjects::SniperEnemy, 25);
	hardWeights.emplace(eGameObjects::MachineGunner, 25);
	hardWeights.emplace(eGameObjects::Roach, 10);
	hardWeights.emplace(eGameObjects::Rat, 25);
	hardWeights.emplace(eGameObjects::Bird, 10);
	hardWeights.emplace(eGameObjects::RadFrog, 20);

	bossWeights.emplace(eGameObjects::SnakeEnemy, 25);
	bossWeights.emplace(eGameObjects::MachineGunner, 10);
	bossWeights.emplace(eGameObjects::Roach, 25);
	bossWeights.emplace(eGameObjects::Rat, 25);
	bossWeights.emplace(eGameObjects::RadFrog, 15);
}

eGameObjects WaveController::weightedRandomEnemy() {
	//Calculate total weight
	int totalWeight = 0;

	//Which weight map to use
	std::unordered_map<eGameObjects, int> enemyWeights;
	if (level == difficultyLevel::EASY) {
		enemyWeights = easyWeights;
	}
	if (level == difficultyLevel::REGULAR) {
		enemyWeights = normalWeights;
	}
	if (level == difficultyLevel::HARD) {
		enemyWeights = hardWeights;
	}
	if (level == difficultyLevel::BOSSDIFFICULTY) {
		enemyWeights = bossWeights;
	}

	for (const auto& [_, weight] : enemyWeights) {
		totalWeight += weight;
	}

	//Generate a random number in the range [0, totalWeight)
	int randomValue = m_pRandom->randn(0,totalWeight - 1);

	// Iterate through the map to select based on weight
	for (const auto& [enemyType, weight] : enemyWeights) {
		if (randomValue < weight) {
			return enemyType; // Return the selected enemy
		}
		randomValue -= weight;
	}

	//This should never returned, but just return a roach ig
	return eGameObjects::Roach;
}

std::vector<eGameObjects> WaveController::enemiesToSpawn() {
	//The first room will always just be some rats
	if (numRoomsExplored == 1) {
		//If it happens to be a big room
		if (waveCost == 30) {
			return { eGameObjects::Roach, eGameObjects::Roach, eGameObjects::Roach, eGameObjects::Roach };
		}
		else {
			return { eGameObjects::Roach, eGameObjects::Roach };
		}
		
	}
	int budget = waveCost;
	std::vector<eGameObjects> enemies;

	// Continue picking enemies until the budget is exhausted
	while (budget > 0) {
		eGameObjects chosenEnemy = weightedRandomEnemy();
		int cost = enemyPriceMap.at(chosenEnemy);

		// Add the chosen enemy if it fits the remaining budget
		if (cost <= budget) {
			enemies.push_back(chosenEnemy);
			budget -= cost;
		}
	}

	return enemies;
}

//This function is purely called by the tube boss, to get its minions based off of a budget
std::vector<eGameObjects> WaveController::enemiesToSpawn(int cost) {
	//The first room will always just be some rats
	int budget = cost;
	std::vector<eGameObjects> enemies;
	level = difficultyLevel::BOSSDIFFICULTY;

	// Continue picking enemies until the budget is exhausted
	while (budget > 0) {
		eGameObjects chosenEnemy = weightedRandomEnemy();
		int cost = enemyPriceMap.at(chosenEnemy);

		// Add the chosen enemy if it fits the remaining budget
		if (cost <= budget) {
			enemies.push_back(chosenEnemy);
			budget -= cost;
		}
	}

	return enemies;
}

float WaveController::getWaveChance() {
	return std::min(1.0f, 0.2f + (0.01f * numRoomsExplored));
}

//Should get called by each room. Spawns a number of waves in the room for the player to fight
void WaveController::startWave(Room* room) {
	//If a wave starts, the players energy needs to go to max. Surely
	m_pPlayer->rechargeEnergy();
	numRoomsExplored++;

	//We want a ramping difficulty as the player goes through more rooms (so at first its quite a bit easier
	//So we actually want to be a little more manual here. So actually
	level = numRoomsExplored <= 4 ? difficultyLevel::EASY : difficultyLevel::REGULAR;
	if (m_pRoomManager->currFloor == 2) {
		level = difficultyLevel::HARD;
	}
	int largeRoomOffset = 0;
	switch (level)
	{
		case EASY:
			largeRoomOffset = room->type == roomTypes::LARGE ? 20 : 0;
			waveCost = std::min(60, largeRoomOffset + (numRoomsExplored * 5));
			break;
		case NORMAL:
			largeRoomOffset = room->type == roomTypes::LARGE ? 40 : 0;
			waveCost = std::min(100, (numRoomsExplored * 10));
			break;
		case HARD:
			largeRoomOffset = room->type == roomTypes::LARGE ? 60 : 0;
			waveCost = std::min(160, (numRoomsExplored * 15));
			break;
		default:
			largeRoomOffset = room->type == roomTypes::LARGE ? 40 : 0;
			waveCost = std::min(120, (numRoomsExplored * 15));
			break;
	}
	

	//We also want a higher chance for more waves to spawn as the amount of rooms progresses aswell
	int numWaves = 1;
	while (m_pRandom->randf() < getWaveChance()) {
		++numWaves;
		//We only want max 3 waves
		if (numWaves == 3) {
			break;
		}
	}


	//Set up the stuff for the waves to spawn
	currWave = numWaves;
	waveActive = true;
	//Spawn the first one
	waveSpawn();
}

void WaveController::startBoss(eGameObjects type, Vector2& pos) {
	//If a wave starts, the players energy needs to go to max. Surely
	m_pPlayer->rechargeEnergy();

	if (type == eGameObjects::Rat_Boss) {
		m_pAudio->loop(eSound::Blueshift);
		bossCount = 1;
	}
	else {
		m_pAudio->loop(eSound::Blueshift);
		bossCount = 1;
	}


	m_pObjectManager->create(type, pos);
	bossActive = true;
}

void WaveController::waveSpawn() {
	if (currWave == 0) {
		//Tell the room manager that its all over
		m_pRoomManager->OnRoomClear();
	}
	currWave--;
	enemyCount = 0;	///<Do this incase some things get messed up
	if (!waveActive) {
		return;
	}
	if (currWave == 0) {
		waveActive = false;
	}

	for (eGameObjects object : enemiesToSpawn()) {
		Vector2* pos = m_pRoomManager->GetCurrentRoom()->getFloorPosEnemy();
		if (pos == nullptr) {
			continue;
		}
		m_pObjectManager->create(object, *(pos));
		enemyCount++;
	}
	
}

//Gets called when an enemy gets killed
void WaveController::enemyDeath() {
	enemyCount--;
	if (enemyCount <= 0) {
		waveSpawn();
	}
}

void WaveController::bossDeath() {
	bossCount--;
	if (bossCount <= 0) {
		m_pRoomManager->OnRoomClear();
		m_pObjectManager->isBoss = false;
		bossActive = false;
		bossCount = 0;
	}
}