#include "Rifle.h"

Rifle::Rifle(const Vector2& pos) : AbstractWeapon(eGameObjects::Rifle, eSprite::Line, pos) {
	RiflePattern *rifleShot = new RiflePattern(.5f, 0.0f, 325, 5, 7, this);
	shots.push_back(rifleShot);
}