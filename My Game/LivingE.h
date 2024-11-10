#pragma once

#include "Object.h"
#include "GameDefines.h"
#include "EventTimer.h"
#include "DynamicCircle.h"

class LivingEntity : public CObject {
public:
    LivingEntity(float health, float damage, float speed, const Vector2& position, eSprite spriteType);
    ~LivingEntity();

    virtual void takeDamage(float amount);
    void move();
    virtual void onDeath();
    void heal(float healAmt);
    void setHealth(float healthAmt);

protected:
    float m_maxHealth;
    float m_health;
    float m_damage;
    float m_speed;
    virtual void CollisionResponse(CObject*);
private:
    LEventTimer* m_pFrameEvent = nullptr; ///< Frame event timer.
    bool isFlashed = false;
};