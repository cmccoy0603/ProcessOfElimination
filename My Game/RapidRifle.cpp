#include "RapidRifle.h"

RapidRifle::RapidRifle(const Vector2& pos) : AbstractWeapon(eSprite::Line, pos) {
	RiflePattern* rifleShot = new RiflePattern(.1f, 0.0f, 325, 5, 7, this);
	shots.push_back(rifleShot);
}