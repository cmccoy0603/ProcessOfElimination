#include "ShotPattern.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"
#include "AbstractWeapon.h"
#include <Timer.h>
#include <Sound.h>
#include "box2d/box2d.h"
#include "Particle.h"
#include "ParticleEngine.h"

ShotPattern::ShotPattern(float cooldown, float energyCost, float projectileSpeed, float projectileDamage, AbstractWeapon* owner, projectileTypes type) {
	speed = projectileSpeed;
	damage = projectileDamage;
	this->type = type;
	source = owner;
	this->cooldown = cooldown;
	this->energyCost = energyCost;
	shotTime = m_pTimer->GetTime();
	//this->cooldown; //= cooldown * m_pPlayer->getCoolDownModifier(); // Apply cooldown modifier
}

//Moving the move away from the weapon itself. So it can have multiple shots all on seperate timers
void ShotPattern::move() {
	if (m_pKeyboard->Down(VK_LBUTTON) && shotTime + (cooldown * m_pPlayer->getCoolDownModifier()) <= m_pTimer->GetTime()) {
		shoot();
	}
}

void ShotPattern::shoot() {
	if (!m_pPlayer->DecreaseEnergy(energyCost)) {
		return;
	}

	// Reset the shot time (they have shot, no longer can they shoot)
	shotTime = m_pTimer->GetTime();

	// Get the vector to the mouse position
	float radians = GetRadians(source->m_vPos, *m_mousePos);

	// Activate all onShoot effects
	for (auto i = source->onShootEffects.begin(); i != source->onShootEffects.end(); i++) {
		// Activate the effect
		(*i)(radians);
	}

	m_pAudio->play(eSound::Shoot, Vector2::Zero, 0.5);

	for (int i = 0; i < 5; i++) {
		float randf = static_cast <float> (rand()) / static_cast <float> (RAND_MAX); //random number from 0.0 to 1.0
		float randomOffset = static_cast <float> (rand()) / static_cast <float> (RAND_MAX); //random number from 0.0 to 1.0
		randomOffset *= PI / 2.0;   //random number from 0.0 to PI/2
		randomOffset -= PI / 4.0;   //random number from -PI/4 to PI/4

		LParticleDesc2D d;
		d.m_nSpriteIndex = (UINT)eSprite::Fragment;
		d.m_vPos = source->m_vPos;
		d.m_fLifeSpan = 0.5f;
		d.m_fMaxScale = 1.0f;
		d.m_fScaleInFrac = 0.2f;
		d.m_fFadeOutFrac = 0.9f;
		Vector2 direction = Vector2(cos(radians + randomOffset), sin(radians + randomOffset));
		direction.Normalize();
		d.m_vVel = direction * (200.0 + 100.0 * randf);
		d.m_vAccel = -direction * 5.0;
		d.m_fRoll = radians + randomOffset - PI / 4.0;
		m_pParticleEngine->create(d); //create particle
	}

	// Now fire the weapon
	onShoot(radians);
}

void ShotPattern::onShoot(float rad) {
	//Should be overriden by children
}

RiflePattern::RiflePattern(float cooldown, float energyCost, float projectileSpeed, float projectileDamage, float inaccuracy, AbstractWeapon* owner, projectileTypes type)
	: ShotPattern(cooldown* m_pPlayer->getCoolDownModifier(), energyCost, projectileSpeed, projectileDamage, owner, type) {
	this->innacuracy = inaccuracy;
}

void RiflePattern::onShoot(float rad) {
	//Get the direction in degrees
	float degrees = XMConvertToDegrees(rad);
	//Apply the innacuracy (So there is a slight difference between the mouse pos and where the shot goes
	float randomFloat = m_pRandom->randf();

	//Shift to be from -innacuracy to +innacuracy
	randomFloat = (randomFloat * 2.0f * innacuracy) - innacuracy;
	degrees += randomFloat;
	//Convert back to radians
	float rads = XMConvertToRadians(degrees);
	//Get the direction vector
	Vector2 direction = Vector2(cosf(rads), sinf(rads));
	direction.Normalize();
	
	//Get the projectile type to spawn
	projectileTypes shot = getProjectileFunc == nullptr ? type : getProjectileFunc();
	float modifiedDamage = damage * source->m_pPlayer->getDamageModifier();

	//Spawn the projectile and shoot it
	Projectile* proj = m_pObjectManager->spawnProjectile(shot, source->m_vPos, m_pPlayer, (direction * speed), modifiedDamage);
}


BurstPattern::BurstPattern(float cooldown, float energyCost, float projectileSpeed, float projectileDamage, float inaccuracy, float burstCooldown, int numShots, AbstractWeapon* owner, projectileTypes type)
	: RiflePattern(cooldown* m_pPlayer->getCoolDownModifier(), energyCost, projectileSpeed, projectileDamage, inaccuracy, owner, type) {
	this->numShots = numShots;
	this->burstCooldown = burstCooldown * m_pPlayer->getCoolDownModifier();
	isBursting = false;
}

void BurstPattern::move() {
	if ((m_pKeyboard->Down(VK_LBUTTON) && shotTime + (cooldown) <= m_pTimer->GetTime()) || (isBursting && burstStartTime + burstCooldown <= m_pTimer->GetTime())) {
		shoot();
	}
}

void BurstPattern::shoot() {
	//Only return if the player doesn't have enough energy if its the first shot of the burst
	if (m_pPlayer->energy < energyCost && !isBursting) {
		return;
	}

	// Get the vector to the mouse position
	float radians = GetRadians(source->m_vPos, *m_mousePos);

	//Drain energy if its the first shot
	if (!isBursting) {
		m_pPlayer->DecreaseEnergy(energyCost);
		//Set up variables for the burst
		burstStartTime = m_pTimer->GetTime();
		isBursting = true;
		shotsFired = 0;

		// Activate all onShoot effects
		for (auto i = source->onShootEffects.begin(); i != source->onShootEffects.end(); i++) {
			// Activate the effect
			(*i)(radians);
		}
	}
	

	//Reset the shot time (they have shot, no longer can they shoot)
	shotTime = m_pTimer->GetTime();
	burstStartTime = m_pTimer->GetTime();

	m_pAudio->play(eSound::Shoot, Vector2::Zero, 0.5);

	for (int i = 0; i < 5; i++) {
		float randf = static_cast <float> (rand()) / static_cast <float> (RAND_MAX); //random number from 0.0 to 1.0
		float randomOffset = static_cast <float> (rand()) / static_cast <float> (RAND_MAX); //random number from 0.0 to 1.0
		randomOffset *= PI / 2.0;   //random number from 0.0 to PI/2
		randomOffset -= PI / 4.0;   //random number from -PI/4 to PI/4

		LParticleDesc2D d;
		d.m_nSpriteIndex = (UINT)eSprite::Fragment;
		d.m_vPos = source->m_vPos;
		d.m_fLifeSpan = 0.5f;
		d.m_fMaxScale = 1.0f;
		d.m_fScaleInFrac = 0.2f;
		d.m_fFadeOutFrac = 0.9f;
		Vector2 direction = Vector2(cos(radians + randomOffset), sin(radians + randomOffset));
		direction.Normalize();
		d.m_vVel = direction * (200.0 + 100.0 * randf);
		d.m_vAccel = -direction * 5.0;
		d.m_fRoll = radians + randomOffset - PI / 4.0;
		m_pParticleEngine->create(d); //create particle
	}

	// Now fire the weapon
	onShoot(radians);

	shotsFired++;

	//If we fired all the shots stop the burst
	if (shotsFired >= numShots) {
		isBursting = false;
	}
}

//The class for the increasing innacuracy class. This just means that as you hold down shoot, the innacuracy of the shot increases
IncreasingSpreadPattern::IncreasingSpreadPattern(float cooldown, float energyCost, float projectileSpeed, float projectileDamage, float inaccuracy, float spreadFactor, AbstractWeapon* owner, projectileTypes type) : RiflePattern(cooldown, energyCost, projectileSpeed, projectileDamage, inaccuracy, owner, type) {
	this->spreadFactor = spreadFactor;
}

void IncreasingSpreadPattern::move() {
	float time = m_pTimer->GetTime();

	//Lerp the start time down to zero so 
	if ((m_pKeyboard->Down(VK_LBUTTON) && shotTime + (cooldown) <= time)) {
		heldDownTime += cooldown;	///<Increase the amount of "time" held down based off of the cooldown
		printf("Held down time: %f\n", heldDownTime);
		shoot();
		lastShotTime = time;
	}
	
	//Decrease the held down time if the adequate cooldown has passed
	if (lastShotTime + coolDownPeriod <= time) {
		heldDownTime = lerp(heldDownTime, 0, .05);
	}
	
}

void IncreasingSpreadPattern::onShoot(float rad) {
	//Get the direction in degrees
	float degrees = XMConvertToDegrees(rad);
	//Apply the innacuracy (So there is a slight difference between the mouse pos and where the shot goes
	float randomFloat = m_pRandom->randf();

	//Shift to be from -innacuracy to +innacuracy
	float tempInnacuracy = innacuracy + (spreadFactor * heldDownTime);		///<Effect innacuracy by the amount of time held down
	randomFloat = (randomFloat * 2.0f * tempInnacuracy) - tempInnacuracy;
	degrees += randomFloat;
	//Convert back to radians
	float rads = XMConvertToRadians(degrees);
	//Get the direction vector
	Vector2 direction = Vector2(cosf(rads), sinf(rads));
	direction.Normalize();

	//Get the projectile type to spawn
	projectileTypes shot = getProjectileFunc == nullptr ? type : getProjectileFunc();
	float modifiedDamage = damage * source->m_pPlayer->getDamageModifier();

	//Spawn the projectile and shoot it
	Projectile* proj = m_pObjectManager->spawnProjectile(shot, source->m_vPos, m_pPlayer, (direction * speed), modifiedDamage);
}





ShotgunPattern::ShotgunPattern(float cooldown, float energyCost, float projectileSpeed, float projectileDamage, float spread, float numShots, AbstractWeapon* owner, projectileTypes type)
	: ShotPattern(cooldown* m_pPlayer->getCoolDownModifier(), energyCost, projectileSpeed, projectileDamage, owner, type) {
	this->spread = spread;
	this->numShots = numShots;
}

void ShotgunPattern::onShoot(float rad) {
	//Get the degrees
	float degrees = XMConvertToDegrees(rad);
	//Get the spread/degrees
	float startDeg = degrees - spread;
	//Find the gap between each shot (one should always be in the middle, so we subtract the number of shots by 1)
	float degGap = (spread * 2) / (numShots - 1);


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