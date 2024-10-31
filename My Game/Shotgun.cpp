#include "Shotgun.h"

Shotgun::Shotgun(const Vector2& pos) : AbstractWeapon(eSprite::Line, pos, .5, 10, 10.0f) {
	ShotgunPattern* shot = new ShotgunPattern(325, damage, 15, 3, this);
	shots.push_back(shot);
}