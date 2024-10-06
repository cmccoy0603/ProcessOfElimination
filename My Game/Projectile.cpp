#include "Projectile.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"
#include "TestEnemy.h"
Projectile::Projectile(float damage, float speed, const Vector2& position, const Vector2& direction, projectileTypes type)
    : CObject(eSprite::Ball, position), m_damage(damage), m_speed(speed), m_direction(direction), m_type(type) {
    lifeTime = m_pTimer->GetTime();
    m_direction.Normalize();
    CalculateBoundingSphere();
}

Projectile::~Projectile() {
    
}

void Projectile::move() {
    //Delete the projectile after 10 seconds of being on the screen
    if (m_pTimer->GetTime() - lifeTime > 5) {
        kill();
    }
    m_vPos += m_direction * m_speed * m_pTimer->GetFrameTime();
    CalculateBoundingSphere();
}

void Projectile::CollisionResponse(const Vector2& norm, float d, CObject* pObj) {
    if (pObj == nullptr) { // collide with edge of world
    }
    TestEnemy* enemy = dynamic_cast<TestEnemy*>(pObj);
    if (enemy) {
        enemy->takeDamage(m_damage);
    }
    // projectiles die on collision
    if (!m_bDead) {
        m_bDead = true; // mark object for deletion
        // You can add any additional effects or logic here
    }
}
void Projectile::CalculateBoundingSphere() {
    // Manually calculate the bounding sphere
    // Assuming the projectile is a small sphere centered at m_vPos
    float radius = 0.5f; // Example radius, adjust as needed
    m_boundingSphere.Center = XMFLOAT3(m_vPos.x, m_vPos.y, 0.0f);
    m_boundingSphere.Radius = radius;
}
Vector2 Projectile::getHitboxSize() const {
    return Vector2(m_boundingSphere.Radius * 2, m_boundingSphere.Radius * 2);
}