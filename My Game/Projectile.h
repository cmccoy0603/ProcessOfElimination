#pragma once

#include "Object.h"
#include "GameDefines.h"

class Projectile : public CObject {
protected:
    virtual void CollisionResponse(const Vector2&, float,
        CObject* = nullptr);

    void CalculateBoundingSphere();

public:
    Projectile(float damage, float speed, const Vector2& position, const Vector2& direction, projectileTypes type);
    ~Projectile();
     void move();
    // void CollisionResponse(const Vector2& norm, float d, CObject* pObj); 
     Vector2 getHitboxSize() const override;
    float m_damage;
    float m_speed;
    Vector2 m_direction;
    projectileTypes m_type;
    float lifeTime;
    BoundingSphere m_boundingSphere;
};