#pragma once
#include "Object.h"
#include "ShotPattern.h"
class AbstractWeapon : public CObject
{
	friend class ShotPattern;
public:
	AbstractWeapon(eSprite t, const Vector2& pos);
	void move();	///<Called every frame. Should be called in the player
	void addOnShootEffect(std::function<void(float)> effect) { onShootEffects.push_back(effect); }	///<Add a function to be called upon shooting
	list <std::function<void(float)>> onShootEffects;
protected:
	list<ShotPattern*> shots;
};

