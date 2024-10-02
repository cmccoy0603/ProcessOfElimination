#include "Projectile.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"

Projectile::Projectile(float damage, float speed, const Vector2& position, const Vector2& direction, projectileTypes type)
    : CObject(eSprite::Ball, position), m_damage(damage), m_speed(speed), m_direction(direction), m_type(type) {
    lifeTime = m_pTimer->GetTime();
    m_direction.Normalize();
}

Projectile::~Projectile() {
    
}

void Projectile::move() {
    //Delete the projectile after 10 seconds of being on the screen
    if (m_pTimer->GetTime() - lifeTime > 5) {
        kill();
    }
    m_vPos += m_direction * m_speed * m_pTimer->GetFrameTime();
}