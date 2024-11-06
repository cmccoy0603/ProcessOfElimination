#include "Burst.h"

Burst::Burst(const Vector2& pos) : AbstractWeapon(eSprite::Line, pos, .25, 10, 1.0f) {
	BurstPattern* BurstShot = new BurstPattern(325, damage, 3, 0.044f, this);
	shots.push_back(BurstShot);
}