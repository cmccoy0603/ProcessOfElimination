#pragma once
#include "AbstractBoss.h"

enum Phase {
	RADIAL,
	SHOTGUN,
	SNIPER,
	INVULNERABLE,
	MACHINE_GUN,
	NONE
};

class TubeBoss : public AbstractBoss
{
public:
	TubeBoss(const Vector2& position);
	void takeDamage(float amount);
	void onDeath();
	int numMinions = 0;
	void onMinionDeath();
	void createShape();

private:
	bool isInvincible = false;
	Vector2 shotgunTarget;
	Phase currPhase = Phase::NONE;
	bool shouldPickPhase = true;
	Phase lastPhase = Phase::NONE;
	int numWaves = 0;
	bool hasDoneMinions = false;
	bool wrapItUpFolks = false;

	Vector2 getPosNearBoss();
	void spawnWave();

	Phase getRandPhase();	///<Returns a random phase thats different from last phase
};

