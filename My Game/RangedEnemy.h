#pragma once

#include "AbstractEnemy.h"
#include "GameDefines.h"

class RangedEnemy : public AbstractEnemy {
public:
    RangedEnemy(float health, float damage, float speed, const Vector2& position, eSprite spriteType, float scrapAmt, moveType type);
    ~RangedEnemy();

    void move();
    void shoot();

protected:
    float m_fireRate;
    float m_damage;
};