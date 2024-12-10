#include "Shotgun.h"

Shotgun::Shotgun(const Vector2& pos) : AbstractWeapon(eGameObjects::Shotgun, eSprite::Line, pos) {
	ShotgunPattern* shot = new ShotgunPattern(.5, 10.0f, 325, 10, 15, 3, this);
	shots.push_back(shot);
}