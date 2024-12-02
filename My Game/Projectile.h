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

    void SetVelocity(Vector2 vel);

    void createShape();
protected:
   void CollisionResponse(CObject*);
};