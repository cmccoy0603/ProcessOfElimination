#pragma once
#include "Common.h"
#include <Component.h>
#include <Settings.h>

class ShotPattern : public LComponent,
	public CCommon,
	public LSettings
{
	friend class AbstractWeapon;
	public:
		ShotPattern(float projectileSpeed, float projectileDamage, AbstractWeapon* owner, projectileTypes type = projectileTypes::Basic);
		virtual void onShoot(float rads);
		void addProjectileFunction(std::function<projectileTypes()> func) { getProjectileFunc = func; }
	protected:
		float speed;
		float damage;
		projectileTypes type;
		AbstractWeapon* source;
		std::function<projectileTypes()> getProjectileFunc = nullptr;
};

class RiflePattern : public ShotPattern {
	public:
		RiflePattern(float projectileSpeed, float projectileDamage, AbstractWeapon* owner, projectileTypes type = projectileTypes::Basic);
		void onShoot(float rads);
};

class ShotgunPattern : public ShotPattern {
	public:
		ShotgunPattern(float projectileSpeed, float projectileDamage, float spread, float numShots, AbstractWeapon* owner, projectileTypes type = projectileTypes::Basic);
		void onShoot(float rads);
	protected:
		float spread;
		float numShots;
};
class BurstPattern : public ShotPattern {
public:
	BurstPattern(float projectileSpeed, float projectileDamage, int burstCount, float burstInterval, AbstractWeapon* owner, projectileTypes type = projectileTypes::Basic);
	void onShoot(float rads) override;
	void startBurst(float rads);
	
protected:
	
	int burstCount;
	float burstInterval;
	int shotsFired;
	float elapsedTime;
	bool isBursting;
	float burstRads;
};



