#include "ShotPattern.h"
#include "ObjectManager.h"
#include "AbstractWeapon.h"
#include "ComponentIncludes.h"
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

	//Spawn the projectile and shoot it
	Projectile* proj = m_pObjectManager->spawnProjectile(shot, source->m_vPos, m_pPlayer);
	proj->m_direction = direction;
	proj->m_speed = speed;
	proj->m_damage = damage;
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

		//Spawn the projectile and shoot it
		Projectile* proj = m_pObjectManager->spawnProjectile(shot, source->m_vPos, m_pPlayer);
		proj->m_direction = direction;
		proj->m_speed = speed;
		proj->m_damage = damage;
	}
	
}
BurstPattern::BurstPattern(float projectileSpeed, float projectileDamage, int burstCount, float burstInterval, AbstractWeapon* owner, projectileTypes type)
	: ShotPattern(projectileSpeed, projectileDamage, owner, type), burstCount(burstCount), burstInterval(burstInterval), shotsFired(0), elapsedTime(0.0f), isBursting(false) {}

void BurstPattern::startBurst(float rads) {
	if (!isBursting) {
		isBursting = true;
		shotsFired = 0;
		elapsedTime = 0.0f;
		burstRads = rads;
	}
}


void BurstPattern::onShoot(float rads) {
	// Initial trigger of the burst
	if (!isBursting) {
		isBursting = true;
		shotsFired = 0;
		elapsedTime = 0.0f;
		burstRads = rads;
	}

	// Only continue if we are in the middle of a burst
	if (isBursting) {
		elapsedTime += m_pTimer->GetFrameTime();

		// Check if it's time for the next shot in the burst
		if (shotsFired < burstCount && elapsedTime >= burstInterval) {
			// Get the direction vector based on the provided angle
			Vector2 direction = Vector2(cosf(burstRads), sinf(burstRads));
			direction.Normalize();

			// Determine the projectile type
			projectileTypes shot = getProjectileFunc == nullptr ? type : getProjectileFunc();

			// Spawn and configure the projectile
			Projectile* proj = m_pObjectManager->spawnProjectile(shot, source->m_vPos, m_pPlayer);
			proj->m_direction = direction;
			proj->m_speed = speed;
			proj->m_damage = damage;

			// Reset timer for the next shot and increment the shot count
			//elapsedTime = 0.0f;
			shotsFired++;
		}

		// End burst sequence if all shots have been fired
		if (shotsFired >= burstCount) {
			isBursting = false;
		}
	}
}
