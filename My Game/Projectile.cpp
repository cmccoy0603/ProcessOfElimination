#include "Projectile.h"
#include "Player.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"
#include <Shape.h>
#include <DynamicCircle.h>

Projectile::Projectile(float damage, float speed, const Vector2& position, const Vector2& direction, projectileTypes type)
    : CObject(eSprite::Ball, position), m_damage(damage), m_speed(speed), m_direction(direction), m_type(type) {
    lifeTime = m_pTimer->GetTime();
    m_direction.Normalize();
    SetVelocity(m_direction * speed);
}

Projectile::~Projectile() {
    
}

CShape* Projectile::createShape() {
    CDynamicCircleDesc d;

    //How bouncy the shape is. 0 is no bounce, 1 is all bounce. Uh just do a mid value for now
    d.m_fElasticity = 0.85f;

    d.m_vPos = m_vPos;
    float w, h; //sprite width and height
    m_pRenderer->GetSize(m_nSpriteIndex, w, h);
    w *= m_fXScale;
    h *= m_fYScale;

    d.m_fRadius = std::fmax(w, h) / 2;

    //A sensor means it doesn't collid with stuff, just senses when the collision is
    d.m_bIsSensor = true;

    m_pShape = dynamic_cast<CDynamicCircle*>(m_pObjectManager->MakeShape(&d));

    return m_pShape;
}

void Projectile::move() {
    //Delete the projectile after 10 seconds of being on the screen
    if (m_pTimer->GetTime() - lifeTime > 5) {
        onDeath();
    }

    GetShape()->SetVel(m_pVelocity);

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