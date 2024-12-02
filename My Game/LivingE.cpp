#include "LivingE.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"

LivingEntity::LivingEntity(float health, float damage, float speed, const Vector2& position, eSprite spriteType)
    : CObject(spriteType, position), m_health(health), m_damage(damage), m_speed(speed), m_maxHealth(health) {
    m_pFrameEvent = new LEventTimer(0.085f, .025f);
}

LivingEntity::~LivingEntity() {
}

void LivingEntity::takeDamage(float amount) {
    m_pAudio->play(eSound::Damage, Vector2::Zero, 0.05);
    m_health -= amount;
    if (!isFlashed) {
        m_f4Tint = XMFLOAT4(100.0f, 100.0f, 100.0f, 1.0); 
        isFlashed = true;
    }
    
    if (m_health <= 0) {
        onDeath();
    }
}

void LivingEntity::move() {
    if (isFlashed && m_pFrameEvent && m_pFrameEvent->Triggered()) {
        m_f4Tint = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0);
        isFlashed = false;
    }

    CObject::move();
}
void LivingEntity::CollisionResponse(CObject* pObj) {
	CObject::CollisionResponse(pObj);

    if (isDead()) {
        return;
    }

    //This code is giving some weird errors right now but it should be how to damage any living entity
    //See if it collided with a projectile and damage
    Projectile* proj = dynamic_cast<Projectile*>(pObj);
    if (proj && proj->team != team) {
        takeDamage(proj->m_damage);
    } 
    

}

void LivingEntity::onDeath() {
    // Implement onDeath logic here
    kill();
}

void LivingEntity::heal(float healAmt) {
    m_health = std::min(m_health + healAmt, m_maxHealth);
}

void LivingEntity::setHealth(float healthAmt) {
    m_health = std::max(healthAmt, m_maxHealth);
}
void LivingEntity::increaseHealthCap(float amount) {
    m_maxHealth += amount;
}
void LivingEntity::increaseSpeedCap(float amount) {
    m_speed += amount;
}