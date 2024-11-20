#include "AbstractBosses.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"
#include <random>
AbstractBoss::AbstractBoss(float health, float damage, float speed, const Vector2& position, eSprite spriteType, float scrapAmt)
    : LivingEntity(health, damage, speed, position, spriteType) {
    m_scrapAmt = scrapAmt;
    m_pObjectManager->addBoss(this);
    team = teams::PREY;
    facingDir = Vector2(0.0, 1.0);
}

AbstractBoss::~AbstractBoss() {
    for (Behavior* behavior : behaviors) {
        delete behavior;
    }
    behaviors.clear();
}

void AbstractBoss::onDeath() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 10);
    dropScrap();
    if (dis(gen) == 1) {
        dropBattery();
    }
    LivingEntity::onDeath();
}

void AbstractBoss::move() {
    //Tick all of the behaviors
    for (auto i = behaviors.begin(); i != behaviors.end(); i++) {
        (*i)->BehaviorTrigger();
    }

    LivingEntity::move();

    if (lockRotation) {
        return;
    }

    //Rotate the enemy to the player
    float angleDiff = GetRadiansBetween(facingDir, m_pPlayer->m_vPos - m_vPos); //angle between current direction and desired direction
    if (abs(angleDiff) > 0.1) {
        if (signbit(angleDiff)) {
            facingDir = RotateVector(facingDir, rotationSpeed * m_pTimer->GetFrameTime()); //rotate counterclockwise
        }
        else {
            facingDir = RotateVector(facingDir, -rotationSpeed * m_pTimer->GetFrameTime());    //rotate clockwise
        }
    }

    m_fRoll = atan2(facingDir.y, facingDir.x);  //set the sprites rotation to match
}

