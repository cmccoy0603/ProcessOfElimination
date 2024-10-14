#pragma once

#include "Object.h"
#include "GameDefines.h"

class LivingEntity : public CObject {
public:
    LivingEntity(float health, float damage, float speed, const Vector2& position, eSprite spriteType);
    ~LivingEntity();

    void takeDamage(float amount);
    void move();
    virtual void onDeath();

protected:
    float m_health;
    float m_damage;
    float m_speed;
    virtual void LivingEntity::CollisionResponse(const BoundingBox&, const Vector2&, CObject*);
};