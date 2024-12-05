#pragma once
#include "LivingE.h"
class ExplosiveBarrel :
    public LivingEntity
{
public:
    ExplosiveBarrel(const Vector2 pos);
    void takeDamage(float amount);
    void onDeath();
    const float radius = 200;
    const float damage = 25.0f;
    bool hasExploded = false;
    void createShape();
};

