#include "LivingE.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"

LivingEntity::LivingEntity(float health, float damage, float speed, const Vector2& position, eSprite spriteType)
    : CObject(spriteType, position), m_health(health), m_damage(damage), m_speed(speed), m_maxHealth(health) {
    m_bStatic = false;
}

LivingEntity::~LivingEntity() {
}

void LivingEntity::takeDamage(float amount) {
    m_health -= amount;
    if (m_health <= 0) {
        onDeath();
    }
}

void LivingEntity::move() {
	CObject::move();
    // Implement movement logic here
}
void LivingEntity::CollisionResponse(const BoundingBox& aabb, const Vector2& norm, CObject* pObj) {
	CObject::CollisionResponse(aabb, norm, pObj);

    //This code is giving some weird errors right now but it should be how to damage any living entity
    /*
    //See if it collided with a projectile and damage
    if (Projectile* proj = dynamic_cast<Projectile*>(pObj) && proj->team != team) {
        takeDamage(proj->m_damage);
    }
    */

}

void LivingEntity::onDeath() {
    // Implement onDeath logic here
    kill();
}

void LivingEntity::heal(float healAmt) {
    m_health = std::max(m_health + healAmt, m_maxHealth);
}

void LivingEntity::setHealth(float healthAmt) {
    m_health = std::max(healthAmt, m_maxHealth);
}
