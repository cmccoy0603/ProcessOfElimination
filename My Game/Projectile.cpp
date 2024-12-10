#include "Projectile.h"
#include "Player.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"
#include "Particle.h"
#include "ParticleEngine.h"
#include "box2d/box2d.h"

Projectile::Projectile(float damage, float speed, const Vector2& position, const Vector2& direction, projectileTypes type)
    : CObject(eSprite::Ball, position), m_damage(damage), m_speed(speed), m_direction(direction), m_type(type) {
    lifeTime = m_pTimer->GetTime();
    m_direction.Normalize();
    SetVelocity(m_direction * speed);
}

Projectile::~Projectile() {
    
}

void Projectile::createShape() {
    float w, h;
    m_pRenderer->GetSize(m_nSpriteIndex, w, h);
    w *= m_fXScale;
    h *= m_fYScale;
    float radius = std::fmax(w, h);
    bodyId = b2CreateBody(worldId, &bodyDef);
    b2Circle circle = { {0, 0}, radius };
    b2ShapeDef shapeDef = b2DefaultShapeDef();
    shapeDef.isSensor = true;
    if (team == teams::SNAKE) {
        shapeDef.filter.categoryBits = collisionTypes::FriendlyProjectiles;
        shapeDef.filter.maskBits = collisionTypes::Environment | collisionTypes::Enemies;
    }
    else if (team == teams::PREY) {
        shapeDef.filter.categoryBits = collisionTypes::EnemyProjectiles;
        shapeDef.filter.maskBits = collisionTypes::Environment | collisionTypes::PlayerLayer;
    }
    b2CreateCircleShape(bodyId, &shapeDef, &circle);
    shapeCreated = true;
}

void Projectile::move() {
    //Delete the projectile after 10 seconds of being on the screen
    if (m_pTimer->GetTime() - lifeTime > maxLife) {
        onDeath();
    }

    if (particleEmitter != nullptr) {
        particleEmitter(this);
    }

    CObject::move();
}

void Projectile::SetVelocity(Vector2 vel) {
    m_pVelocity = vel;
    //Now face this direction
    m_fRoll = atan2(vel.y, vel.x);  //set the sprites rotation to match

}

void Projectile::CollisionResponse(CObject* pObj) {
    CObject::CollisionResponse(pObj);

    //On hit effect needs to be activated
    for (std::function<void(CObject*, Vector2)> hitEffect : onHitEffects) {
        hitEffect(pObj, m_vPos);    ///<Call each one and pass the pObj. WARNING: Can be null
    }

    //If it is piercing and it isn't colliding with a wall
    if (isPiercing && pObj != nullptr) {
        return;
    }

    if (!m_bDead) {
        LParticleDesc2D d;

        d.m_nSpriteIndex = (UINT)eSprite::Smoke;
        d.m_vPos = m_vPos;
        d.m_fLifeSpan = 0.5f;
        d.m_fMaxScale = 0.5f;
        d.m_fScaleInFrac = 0.2f;
        d.m_fFadeOutFrac = 0.8f;
        d.m_fScaleOutFrac = d.m_fFadeOutFrac;

        m_pParticleEngine->create(d); //create particle

        onDeath();  ///<Kill the projectile by calling onDeath :)
    }
}