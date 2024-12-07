#pragma once

#include "Object.h"
#include "GameDefines.h"
#include "EventTimer.h"
#include "box2d/box2d.h"

class LivingEntity : 
    public CObject,
    public CCommon  // Only LivingEntity inherits from CCommon 
{
public:
    LivingEntity(float health, float damage, float speed, const Vector2& position, eSprite spriteType);
    ~LivingEntity();

    virtual void takeDamage(float amount);
    void move();
    virtual void onDeath();
    void heal(float healAmt);
    void setHealth(float healthAmt);
    void increaseHealthCap(float amount);
    void increaseSpeedCap(float amount);
protected:
    float m_maxHealth;
    float m_health;
    float m_damage;
    float m_speed;
    virtual void CollisionResponse(CObject*);
    XMFLOAT4 defaultTint = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0);
private:
    LEventTimer* m_pFrameEvent = nullptr; ///< Frame event timer.
    bool isFlashed = false;
};