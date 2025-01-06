#include "BetterRifle.h"

BetterRifle::BetterRifle(const Vector2& pos) : AbstractWeapon(eGameObjects::BetterRifle, eSprite::Line, pos) {
	RiflePattern* BetterRifleShot = new RiflePattern(.4f, 5.0f, 425, 10, 5, this);
	shots.push_back(BetterRifleShot);
}