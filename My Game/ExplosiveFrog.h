#pragma once
#include "AbstractEnemy.h"
class ExplosiveFrog :
    public AbstractEnemy
{
public:
    ExplosiveFrog(const Vector2& position);
    void onDeath();
protected:
    void CollisionResponse(CObject*);
private:
    void explode();
    bool hasExploded = false;
    float radius = 100.0f;
    float explosionDamage = 10.0f;
};

