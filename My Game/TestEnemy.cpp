#include "TestEnemy.h"
#include "ComponentIncludes.h"
#include "Player.h"
#include "Projectile.h"

TestEnemy::TestEnemy(const Vector2& pos)
    : AbstractEnemy(25.0f, 5.0f, 150.0f, pos, eSprite::LogoSprite, 0.0f, moveType::Stationary) {
    m_fXScale = 0.45f;
    m_fYScale = 0.45f;

    // Add radial shoot
    Behavior* radialBehavior = new RadialShoot(1, 1.5f, 375.0f, 6, this);
    behaviors.push_back(radialBehavior);

    // Add shotgun shoot
    Behavior* shotGunBehavior = new ShotgunShoot(1, 1.0f, 450.0f, 4, 20, this);
    shotGunBehavior->SetTarget([&]() { return m_pPlayer->m_vPos; });
    behaviors.push_back(shotGunBehavior);

    // Just follows the player
    Behavior* followBehavior = new FollowBehavior(175.0f, this);
    followBehavior->AddCondition([&]() { return m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) < 700.0f; });
    followBehavior->SetTarget([&]() { return m_pPlayer->m_vPos; });
    behaviors.push_back(followBehavior);

    CalculateBoundingBox();
}

void TestEnemy::CollisionResponse(const Vector2& norm, float d, CObject* pObj) {
    if (m_bDead) return; // already dead, bail out

    if (pObj && dynamic_cast<Projectile*>(pObj)) { // collision with bullet
        Projectile* projectile = static_cast<Projectile*>(pObj);

        takeDamage(projectile->m_damage); // use LivingEntity's takeDamage method
        if (m_bDead) {
            
        }
        else {
            
            const float f = 0.5f + 0.5f * (float)m_health / m_health; // health fraction
            m_f4Tint = XMFLOAT4(1.0f, f, f, 0); // redden the sprite to indicate damage
        }
    }

    LivingEntity::CollisionResponse(norm, d, pObj); // default collision response
}
Vector2 TestEnemy::getHitboxSize() const {
    return Vector2(m_boundingBox.Extents.x * 2, m_boundingBox.Extents.y * 2);
}
void TestEnemy::CalculateBoundingBox() {
    // Initialize min and max points
    Vector2 minPoint = m_vPos;
    Vector2 maxPoint = m_vPos;

    // Update min and max points based on the enemy's size and position
    // Assuming the enemy's size is defined by m_fXScale and m_fYScale
    Vector2 halfSize(m_fXScale, m_fYScale);

    minPoint.x -= halfSize.x;
    minPoint.y -= halfSize.y;
    maxPoint.x += halfSize.x;
    maxPoint.y += halfSize.y;

    // Calculate center and extents
    Vector2 center = (minPoint + maxPoint) * 0.5f;
    Vector2 extents = (maxPoint - minPoint) * 0.5f;

    // Update bounding box
    m_boundingBox.Center = XMFLOAT3(center.x, center.y, 0.0f);
    m_boundingBox.Extents = XMFLOAT3(extents.x, extents.y, 0.0f);
}