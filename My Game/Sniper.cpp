#include "Sniper.h"

Sniper::Sniper(const Vector2& pos) : AbstractWeapon(eGameObjects::Sniper, eSprite::Line, pos) {
	RiflePattern* SniperShot = new RiflePattern(.95, 20.0f, 525, 30, 0, this, projectileTypes::Piercing);
	shots.push_back(SniperShot);
}