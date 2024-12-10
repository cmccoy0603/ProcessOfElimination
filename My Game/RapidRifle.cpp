#include "RapidRifle.h"

RapidRifle::RapidRifle(const Vector2& pos) : AbstractWeapon(eGameObjects::MachineGun, eSprite::Line, pos) {
	IncreasingSpreadPattern* rifleShot = new IncreasingSpreadPattern(.1f, 1.0f, 450, 3, 8, 7, this);
	shots.push_back(rifleShot);
}