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
	enemyCount = 0;
	numRoomsExplored = 0;
	initializeMap();
}

void WaveController::clear() {
	numRoomsExplored = 0;
	enemyCount = 0;
}

void WaveController::initializeMap() {
	enemyPriceMap.emplace(eGameObjects::SnakeEnemy, 10);
	enemyPriceMap.emplace(eGameObjects::SniperEnemy, 15);
	enemyPriceMap.emplace(eGameObjects::MachineGunner, 15);
	enemyPriceMap.emplace(eGameObjects::Roach, 5);

	easyWeights.emplace(eGameObjects::SnakeEnemy, 10);
	easyWeights.emplace(eGameObjects::SniperEnemy, 10);
	easyWeights.emplace(eGameObjects::MachineGunner, 5);
	easyWeights.emplace(eGameObjects::Roach, 75);

	normalWeights.emplace(eGameObjects::SnakeEnemy, 25);
	normalWeights.emplace(eGameObjects::SniperEnemy, 25);
	normalWeights.emplace(eGameObjects::MachineGunner, 25);
	normalWeights.emplace(eGameObjects::Roach, 25);
}

eGameObjects WaveController::getRandomEnemy() {
	enemyType = m_pRandom->randn(0,2);
	switch (enemyType) {
	case 0:
		return eGameObjects::SnakeEnemy;
		break;
	case 1:
		return eGameObjects::SniperEnemy;
		break;
	case 2:
		return eGameObjects::MachineGunner;
		break;
	}
}

eGameObjects WaveController::weightedRandomEnemy() {
	//Calculate total weight
	int totalWeight = 0;

	//Which weight map to use
	const std::unordered_map<eGameObjects, int>& enemyWeights = level == difficultyLevel::EASY ? easyWeights : normalWeights;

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

float WaveController::getWaveChance() {
	return std::min(1.0f, 0.2f + (0.02f * numRoomsExplored));
}

//Should get called by each room. Spawns a number of waves in the room for the player to fight
void WaveController::startWave(Room* room) {
	//If a wave starts, the players energy needs to go to max. Surely
	m_pPlayer->rechargeEnergy();
	numRoomsExplored++;

	//We want a ramping difficulty as the player goes through more rooms (so at first its quite a bit easier
	//So we actually want to be a little more manual here. So actually
	level = numRoomsExplored < 4 ? difficultyLevel::EASY : difficultyLevel::REGULAR;
	int largeRoomOffset = 0;
	switch (level)
	{
		case EASY:
			largeRoomOffset = room->type == roomTypes::LARGE ? 20 : 0;
			waveCost = std::min(60, largeRoomOffset + (numRoomsExplored * 10));
			break;
		case NORMAL:
			largeRoomOffset = room->type == roomTypes::LARGE ? 40 : 0;
			waveCost = std::min(120, (numRoomsExplored * 15));
			break;
		default:
			largeRoomOffset = room->type == roomTypes::LARGE ? 40 : 0;
			waveCost = std::min(120, (numRoomsExplored * 15));
			break;
	}
	

	//We also want a higher chance for more waves to spawn as the amount of rooms progresses aswell
	int numWaves = 1;
	while (rand() / float(RAND_MAX) < getWaveChance()) {
		++numWaves;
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


	m_pObjectManager->create(eGameObjects::Rat_Boss, pos);
	bossCount++;
	bossActive = true;
}

void WaveController::waveSpawn() {
	if (currWave == 0) {
		//Tell the room manager that its all over
		m_pRoomManager->OnRoomClear();
	}
	currWave--;
	if (!waveActive) {
		return;
	}
	if (currWave == 0) {
		waveActive = false;
	}

	for (eGameObjects object : enemiesToSpawn()) {
		Vector2* pos = m_pRoomManager->GetCurrentRoom()->getFloorPos();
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
		SetGameState(GameState::Victory);
	}
}