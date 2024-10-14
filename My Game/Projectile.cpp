#include "Projectile.h"
#include "Player.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"

Projectile::Projectile(float damage, float speed, const Vector2& position, const Vector2& direction, projectileTypes type)
    : CObject(eSprite::Ball, position), m_damage(damage), m_speed(speed), m_direction(direction), m_type(type) {
    lifeTime = m_pTimer->GetTime();
    m_direction.Normalize();
	m_bStatic = false;
}

Projectile::~Projectile() {
    
}

void Projectile::move() {
	CObject::move();
    //Delete the projectile after 10 seconds of being on the screen
    if (m_pTimer->GetTime() - lifeTime > 5) {
        kill();
    }
    m_vPos += m_direction * m_speed * m_pTimer->GetFrameTime();
}
void Projectile::CollisionResponse(const BoundingBox& aabb, const Vector2& norm, CObject* pObj) {
    if (dynamic_cast<Player*>(pObj)) {
        return;
    }

    if (!m_bDead) {
        m_bDead = true; //mark object for deletion

    }  //if
   


        //bullets die on collision

        
}