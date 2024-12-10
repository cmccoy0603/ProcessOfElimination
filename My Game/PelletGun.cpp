#include "PelletGun.h"

PelletGun::PelletGun(const Vector2& pos) : AbstractWeapon(eGameObjects::PelletGun, eSprite::Line, pos) {
	ShotgunPattern* spreadShot = new ShotgunPattern(.25f, 2.5f, 300, 2, 40, 3, this, projectileTypes::Small);
	RiflePattern* bigShot = new RiflePattern(1.5f, 15.0f, 250, 20, 0, this, projectileTypes::BigPiercing);
	shots.push_back(spreadShot);
	shots.push_back(bigShot);
}