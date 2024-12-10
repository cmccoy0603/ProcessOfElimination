#include "RocketLauncher.h"

RocketLauncher::RocketLauncher(const Vector2& pos) : AbstractWeapon(eGameObjects::RocketLauncher, eSprite::Line, pos) {
	RiflePattern* rifleShot = new RiflePattern(2.0f, 30.0f, 500, 10, 0, this, projectileTypes::Rocket);
	shots.push_back(rifleShot);
}