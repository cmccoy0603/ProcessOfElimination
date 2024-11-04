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
protected:
   void CollisionResponse(const Vector2&, float d);
   void Projectile::CollisionResponse(const BoundingBox&, const Vector2&, CObject*);
};