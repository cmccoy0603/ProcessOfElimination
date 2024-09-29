#include "Projectile.h"
#include "ComponentIncludes.h"
Projectile::Projectile(float damage, float speed, const Vector2& position, const Vector2& direction, projectileTypes type)
    : CObject(eSprite::Ball, position), m_damage(damage), m_speed(speed), m_direction(direction), m_type(type) {
    m_direction.Normalize();
}

void Projectile::move() {
   
    m_vPos.x += m_direction.x * m_speed * m_pTimer->GetFrameTime();
    m_vPos.y += m_direction.y * m_speed * m_pTimer->GetFrameTime();
}