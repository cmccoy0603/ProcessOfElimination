#include "BetterRifle.h"

BetterRifle::BetterRifle(const Vector2& pos) : AbstractWeapon(eSprite::Line, pos) {
	RiflePattern* BetterRifleShot = new RiflePattern(.7f, 1.0f, 325, 9, 7, this);
	shots.push_back(BetterRifleShot);
}