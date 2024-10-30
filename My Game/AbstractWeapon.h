#pragma once
#include "Object.h"
#include "ShotPattern.h"
class AbstractWeapon : public CObject
{
public:
	AbstractWeapon(eSprite t, const Vector2& pos, float cooldown, float damage, float energyCost = 0);
	void move();	///<Called every frame. Should be called in the player
	void shoot();	///<Shoot. Calls a method to get the 
	virtual void fireInTheHole(float rads);	///<Function to spawn projectiles for the weapon (or more like what the weapon does after firing)
	void addOnShootEffect(std::function<void(float)> effect) { onShootEffects.push_back(effect); }	///<Add a function to be called upon shooting

protected:
	float cooldown;
	float shotTime;
	float damage;
	float energyCost;
	list <std::function<void(float)>> onShootEffects;
	list<ShotPattern*> shots;
};

