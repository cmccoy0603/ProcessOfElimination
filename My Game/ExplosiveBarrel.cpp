#include "ExplosiveBarrel.h"
#include "ObjectManager.h"
#include "ParticleManager.h"
#include <Sound.h>

ExplosiveBarrel::ExplosiveBarrel(const Vector2 pos) : LivingEntity(10.0f, 0.0, 0.0, pos, eSprite::ExplosiveBarrel) {
}

void ExplosiveBarrel::takeDamage(float amount) {
	LivingEntity::takeDamage(amount);
	//Get the health percentage
	const float f = 0.5f + 0.5f * (float)m_health / m_maxHealth;
	//Make it red to indicate damage
	defaultTint = XMFLOAT4(f, f, f, 0);

}
void ExplosiveBarrel::onDeath() {
	//explode
	//Get all living entities in range
	if (!hasExploded) {
		//Have to update this or everything breaks
		hasExploded = true;
		vector<LivingEntity*> entitiesInRange = m_pObjectManager->getLivingEntitiesInRange(this, radius);
		m_pAudio->play(eSound::Explosion, Vector2::Zero, .8f);
		m_pParticleManager->PlayExplosion(m_vPos, radius);
		//Damage them
		for (LivingEntity* entity : entitiesInRange) {
			//Don't damage itself, its already dead
			if (entity == this) {
				continue;
			}
			entity->takeDamage(damage);
		}
	}
	
	//Then die
	LivingEntity::onDeath();
}

void ExplosiveBarrel::createShape() {
	bodyId = b2CreateBody(worldId, &bodyDef);

	float w, h;
	m_pRenderer->GetSize(m_nSpriteIndex, w, h);

	b2Polygon wallBox = b2MakeBox(w / 2, h / 2);
	b2ShapeDef shapeDef = b2DefaultShapeDef();

	shapeDef.filter.categoryBits = collisionTypes::Environment;
	shapeDef.filter.maskBits = collisionTypes::Environment | collisionTypes::Enemies | collisionTypes::PlayerLayer | collisionTypes::FriendlyProjectiles | collisionTypes::EnemyProjectiles;

	b2CreatePolygonShape(bodyId, &shapeDef, &wallBox);

	shapeCreated = true;
}