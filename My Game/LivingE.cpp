#include "LivingE.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"

LivingEntity::LivingEntity(float health, float damage, float speed, const Vector2& position, eSprite spriteType)
    : CObject(spriteType, position), m_health(health), m_damage(damage), m_speed(speed) {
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
    // Implement movement logic here
}

void LivingEntity::onDeath() {
    // Implement onDeath logic here
    kill();
}
