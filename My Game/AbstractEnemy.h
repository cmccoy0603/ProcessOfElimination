#pragma once

#include "LivingE.h"
#include "GameDefines.h"

class AbstractEnemy : public LivingEntity {
public:
    AbstractEnemy(float health, float damage, float speed, const Vector2& position, eSprite spriteType, float scrapAmt, moveType type);
    ~AbstractEnemy();

    void move();
    void onDeath();
    void dropScrap();

protected:
    float m_scrapAmt;
    moveType type;
};