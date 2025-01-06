#include "BurstRifle.h"

BurstRifle::BurstRifle(const Vector2& pos) : AbstractWeapon(eGameObjects::BurstRifle, eSprite::Line, pos) {
	BurstPattern* shot = new BurstPattern(.70f, 15.0f, 375, 10, 8, .1f, 4, this, projectileTypes::Blue);
	shots.push_back(shot);
}