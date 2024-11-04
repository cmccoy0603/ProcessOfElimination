#pragma once

#include "Object.h"
#include "GameDefines.h"
#include "EventTimer.h"

class LivingEntity : public CObject {
public:
    LivingEntity(float health, float damage, float speed, const Vector2& position, eSprite spriteType);
    ~LivingEntity();

    void takeDamage(float amount);
    void move();
    virtual void onDeath();
    void heal(float healAmt);
    void setHealth(float healthAmt);
    Vector2 velocity;
    

protected:
    float m_maxHealth;
    float m_health;
    float m_damage;
    float m_speed;
    virtual void LivingEntity::CollisionResponse(const BoundingBox&, const Vector2&, CObject*);
private:
    LEventTimer* m_pFrameEvent = nullptr; ///< Frame event timer.
    bool isFlashed = false;
};