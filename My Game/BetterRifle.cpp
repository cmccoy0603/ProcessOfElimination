#include "BetterRifle.h"

BetterRifle::BetterRifle(const Vector2& pos) : AbstractWeapon(eGameObjects::BetterRifle, eSprite::Line, pos) {
	RiflePattern* BetterRifleShot = new RiflePattern(.5f, 5.0f, 375, 9, 7, this);
	shots.push_back(BetterRifleShot);
}