#pragma once

#include "Object.h"
#include "GameDefines.h"

class Projectile : public CObject {
public:
    Projectile(float damage, float speed, const Vector2& position, const Vector2& direction, projectileTypes type);
    ~Projectile();
     void move();

    float m_damage;
    float m_speed;
    Vector2 m_direction;
    projectileTypes m_type;
    float lifeTime;
    bool isPiercing = false;

    std::function<void(Projectile*)> particleEmitter = nullptr;
    
    void addHitEffect(std::function<void(CObject*, Vector2)> effect) { onHitEffects.push_back(effect); }

    float emitTime = 0;

    void SetVelocity(Vector2 vel);

    float maxLife = 5.0f;

    void createShape();
protected:
   void CollisionResponse(CObject*);
   std::vector<std::function<void(CObject*, Vector2)>> onHitEffects;
};