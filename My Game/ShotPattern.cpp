#include "ShotPattern.h"
#include "ObjectManager.h"
#include "AbstractWeapon.h"
#include "box2d/box2d.h"

ShotPattern::ShotPattern(float projectileSpeed, float projectileDamage, AbstractWeapon* owner, projectileTypes type) {
	speed = projectileSpeed;
	damage = projectileDamage;
	this->type = type;
	source = owner;
}

void ShotPattern::onShoot(float rad) {
	//Should be overriden by children
}

RiflePattern::RiflePattern(float projectileSpeed, float projectileDamage, AbstractWeapon* owner, projectileTypes type) : ShotPattern(projectileSpeed, projectileDamage, owner, type) {

}

void RiflePattern::onShoot(float rad) {
	//Get the direction vector
	Vector2 direction = Vector2(cosf(rad), sinf(rad));
	direction.Normalize();
	
	//Get the projectile type to spawn
	projectileTypes shot = getProjectileFunc == nullptr ? type : getProjectileFunc();
	float modifiedDamage = damage * source->m_pPlayer->getDamageModifier();

	//Spawn the projectile and shoot it
	Projectile* proj = m_pObjectManager->spawnProjectile(shot, source->m_vPos, m_pPlayer, (direction * speed), modifiedDamage);
}

ShotgunPattern::ShotgunPattern(float projectileSpeed, float projectileDamage, float spread, float numShots, AbstractWeapon* owner, projectileTypes type) : ShotPattern(projectileSpeed, projectileDamage, owner, type) {
	this->spread = spread;
	this->numShots = numShots;
}

void ShotgunPattern::onShoot(float rad) {
	//Get the degrees
	float degrees = XMConvertToDegrees(rad);
	//Get the spread/degrees
	float startDeg = degrees - spread;
	//Find the gap between each shot
	float degGap = (spread * 2) / numShots;


	for (int i = 0; i < numShots; i++) {
		//Get the projectiles direction
		float rads = XMConvertToRadians((startDeg)+(i * degGap));
		Vector2 direction = Vector2(cosf(rads), sinf(rads));
		direction.Normalize();

		//Get the projectile type to spawn
		projectileTypes shot = getProjectileFunc == nullptr ? type : getProjectileFunc();
		float modifiedDamage = damage * source->m_pPlayer->getDamageModifier();

		//Spawn the projectile and shoot it
		Projectile* proj = m_pObjectManager->spawnProjectile(shot, source->m_vPos, m_pPlayer, direction * speed, modifiedDamage);
	}
	
}