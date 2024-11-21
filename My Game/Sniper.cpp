#include "Sniper.h"

Sniper::Sniper(const Vector2& pos) : AbstractWeapon(eSprite::Line, pos, .95, 30, 20.0f) {
	RiflePattern* SniperShot = new RiflePattern(525, damage, this, projectileTypes::Piercing);
	shots.push_back(SniperShot);
}