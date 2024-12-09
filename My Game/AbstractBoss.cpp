#include "AbstractBoss.h"
#include "WaveController.h"

AbstractBoss::AbstractBoss(float health, float damage, float speed, const Vector2& position, eSprite spriteType, float scrapAmt) : AbstractEnemy(health, damage, speed, position, spriteType, scrapAmt) {

}

void AbstractBoss::onDeath() {
    m_pWaveController->bossDeath();
    dropScrap();
    LivingEntity::onDeath();
}

void AbstractBoss::onMinionDeath() {
    return;
}