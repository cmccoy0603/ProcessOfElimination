#include "Rifle.h"

Rifle::Rifle(const Vector2& pos) : AbstractWeapon(eSprite::Line, pos, .001, 10, 0.0f) {
	RiflePattern *rifleShot = new RiflePattern(325, damage, this);
	shots.push_back(rifleShot);
}