#include "Projectile.h"
#include "Player.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"
#include "box2d/box2d.h"

Projectile::Projectile(float damage, float speed, const Vector2& position, const Vector2& direction, projectileTypes type)
    : CObject(eSprite::Ball, position), m_damage(damage), m_speed(speed), m_direction(direction), m_type(type) {
    lifeTime = m_pTimer->GetTime();
    m_direction.Normalize();
    SetVelocity(m_direction * speed);
}

Projectile::~Projectile() {
    
}

void Projectile::move() {
    //Delete the projectile after 10 seconds of being on the screen
    if (m_pTimer->GetTime() - lifeTime > 5) {
        onDeath();
    }

    CObject::move();
}

void Projectile::CollisionResponse(CObject* pObj) {
    //Check to see if it didn't just collide with another projectile (or something from the same team)
    if (dynamic_cast<Projectile*>(pObj) != nullptr || pObj->team == team || pObj->isDead()) {
        return;
    }

    if (!m_bDead) {
        onDeath();  ///<Kill the projectile by calling onDeath :)
    }
}