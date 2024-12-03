#include "ExplosiveBarrel.h"
#include "ObjectManager.h"
#include "ParticleManager.h"

ExplosiveBarrel::ExplosiveBarrel(const Vector2 pos) : LivingEntity(20.0f, 0.0, 0.0, pos, eSprite::ExplosiveBarrel) {
	m_fXScale = 0.5f;
	m_fYScale = 0.5f;
}

void ExplosiveBarrel::takeDamage(float amount) {
	LivingEntity::takeDamage(amount);
	//Get the health percentage
	const float f = 0.5f + 0.5f * (float)m_health / m_maxHealth;
	//Make it red to indicate damage
	m_f4Tint = XMFLOAT4(1.0f, f, f, 0);

}
void ExplosiveBarrel::onDeath() {
	//explode
	//Get all living entities in range
	if (!hasExploded) {
		//Have to update this or everything breaks
		hasExploded = true;

		vector<LivingEntity*> entitiesInRange = m_pObjectManager->getLivingEntitiesInRange(this, radius);
		//Damage them
		for (LivingEntity* entity : entitiesInRange) {
			//Don't damage itself, its already dead
			if (entity == this) {
				continue;
			}
			entity->takeDamage(damage);
		}

		//Spawn some particles
		m_pParticleManager->PlayExplosion(m_vPos, radius);
	}
	
	//Then die
	LivingEntity::onDeath();
}