#pragma once
#include "Common.h"
#include <Component.h>
#include <Settings.h>
#include "EventTimer.h"
class ShotPattern : public LComponent,
	public CCommon,
	public LSettings
{
	friend class AbstractWeapon;
	public:
		ShotPattern(float cooldown, float energyCost, float projectileSpeed, float projectileDamage, AbstractWeapon* owner, projectileTypes type = projectileTypes::Basic);
		virtual void move();
		virtual void onShoot(float rads);
		void addProjectileFunction(std::function<projectileTypes()> func) { getProjectileFunc = func; }
	protected:
		float cooldown;
		float energyCost;
		float speed;
		float damage;
		projectileTypes type;
		AbstractWeapon* source;
		std::function<projectileTypes()> getProjectileFunc = nullptr;
		float shotTime;
		virtual void shoot();
};

class RiflePattern : public ShotPattern {
	public:
		RiflePattern(float cooldown, float energyCost, float projectileSpeed, float projectileDamage, float inaccuracy, AbstractWeapon* owner, projectileTypes type = projectileTypes::Basic);
		virtual void onShoot(float rads);
	protected:
		float innacuracy;
};

class BurstPattern : public RiflePattern {
public:
	BurstPattern(float cooldown, float energyCost, float projectileSpeed, float projectileDamage, float inaccuracy, float burstCooldown, int numShots, AbstractWeapon* owner, projectileTypes type = projectileTypes::Basic);
	void move();
protected:
	float burstCooldown;	///<The cooldown between each shot during the burst
	float burstStartTime;
	int shotsFired;
	int numShots;			///<Number of shots fired during the burst
	bool isBursting;		///<Is the weapon currently in burst firing mode
	void shoot();
};

class IncreasingSpreadPattern : public RiflePattern {
public:
	IncreasingSpreadPattern(float cooldown, float energyCost, float projectileSpeed, float projectileDamage, float inaccuracy, float spreadFactor, AbstractWeapon* owner, projectileTypes type = projectileTypes::Basic);
	void move();
	void onShoot(float rads);
protected:
	float spreadFactor;
	float heldDownTime = 0;
	float lastShotTime = 0;
	float coolDownPeriod = 1.25f;
};

class ShotgunPattern : public ShotPattern {
	public:
		ShotgunPattern(float cooldown, float energyCost, float projectileSpeed, float projectileDamage, float spread, float numShots, AbstractWeapon* owner, projectileTypes type = projectileTypes::Basic);
		void onShoot(float rads);
	protected:
		float spread;
		float numShots;
};




