#include "ExplosiveFrog.h"
#include "Player.h"
#include <Sound.h>
#include "ParticleManager.h"
#include "ObjectManager.h"

ExplosiveFrog::ExplosiveFrog(const Vector2& position) : AbstractEnemy(15,5,100,position,eSprite::RadFrog, 1) {
    m_fXScale = 1.25;
    m_fYScale = 1.25;

    m_f4Tint = XMFLOAT4(3,3,3,1);
    defaultTint = m_f4Tint;

    isMelee = true;

    //Just follows the player
    Behavior* followBehavior = new FollowBehavior(300, this);
    followBehavior->AddCondition([&]() {return m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) < 700; });
    followBehavior->SetTarget([&]() {return m_pPlayer->m_vPos; });
    behaviors.push_back(followBehavior);
}

void ExplosiveFrog::onDeath() {
    //Explode
    explode();

    AbstractEnemy::onDeath();
}

void ExplosiveFrog::CollisionResponse(CObject* obj) {
    LivingEntity::CollisionResponse(obj);

    //Also do collision damage
    //If its hitting the player do some contact damage
    if (obj == m_pPlayer) {
        m_pPlayer->takeDamage(m_damage);
        //Explode
        explode();
        //Then die
        kill();
    }

}

void ExplosiveFrog::explode() {
    if (!hasExploded) {
        //Have to update this or everything breaks
        hasExploded = true;
        vector<LivingEntity*> entitiesInRange = m_pObjectManager->getLivingEntitiesInRange(this, radius);
        m_pAudio->play(eSound::Explosion, Vector2::Zero, .8f);
        m_pParticleManager->PlayExplosion(m_vPos, radius);
        //Damage them
        for (LivingEntity* entity : entitiesInRange) {
            //Don't damage itself, its already dead
            if (entity == this) {
                continue;
            }
            entity->takeDamage(explosionDamage);
        }
    }
}