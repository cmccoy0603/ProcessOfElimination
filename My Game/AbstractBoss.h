#pragma once

#include "AbstractEnemy.h"

class AbstractBoss : public AbstractEnemy {
public:
    AbstractBoss(float health, float damage, float speed, const Vector2& position, eSprite spriteType, float scrapAmt);
    virtual void onMinionDeath();

    void onDeath();

protected:
    void bossDrop();
};