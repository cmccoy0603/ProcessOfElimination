#include "LivingE.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"

LivingEntity::LivingEntity(float health, float damage, float speed, const Vector2& position, eSprite spriteType)
    : CObject(spriteType, position), m_health(health), m_damage(damage), m_speed(speed) {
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

}

void LivingEntity::onDeath() {
    // Implement onDeath logic here
    kill();
}
