#include "Projectile.h"
#include "Player.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"

Projectile::Projectile(float damage, float speed, const Vector2& position, const Vector2& direction, projectileTypes type)
    : CObject(eSprite::Ball, position), m_damage(damage), m_speed(speed), m_direction(direction), m_type(type) {
    lifeTime = m_pTimer->GetTime();
    m_direction.Normalize();
	m_bStatic = true;
    m_shouldPush = false;
}

Projectile::~Projectile() {
    
}

void Projectile::move() {
	CObject::move();
    //Delete the projectile after 10 seconds of being on the screen
    if (m_pTimer->GetTime() - lifeTime > 5) {
        onDeath();
    }
    m_vPos += m_direction * m_speed * m_pTimer->GetFrameTime();
}
void Projectile::CollisionResponse(const BoundingBox& aabb, const Vector2& norm, CObject* pObj) {
    if (dynamic_cast<Projectile*>(pObj) != nullptr || pObj->team == team) {
        return;
    }

    //Could call all projectile on hit effects (if those exist)

    //Just kill the projectile when it hits something
    if (!m_bDead) {
        onDeath();  ///<Kill the projectile by calling onDeath :)

    }
}

void Projectile::CollisionResponse(const Vector2&, float d) {
    //KILL KILL KILL KILL KILL KILL
    if (!m_bDead) {
        onDeath();  ///<Kill the projectile by calling onDeath :)
    }
}