#include "AbstractEnemy.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"

AbstractEnemy::AbstractEnemy(float health, float damage, float speed, const Vector2& position, eSprite spriteType, float scrapAmt)
    : LivingEntity(health, damage, speed, position, spriteType) {
    m_scrapAmt = scrapAmt;
    m_pObjectManager->addEnemy(this);
    team = teams::PREY;
    facingDir = Vector2(0.0, 1.0);
}

AbstractEnemy::~AbstractEnemy() {
    for (Behavior* behavior : behaviors) {
        delete behavior;
    }
    behaviors.clear();
}

void AbstractEnemy::onDeath() {
    dropScrap();
    LivingEntity::onDeath();
}

void AbstractEnemy::move() {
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

void AbstractEnemy::dropScrap() {
    //Drop scrap at position
    CObject* object = m_pObjectManager->createPickup(eGameObjects::Scrap, m_vPos);
    CurrencyDrop* scrapDrop = dynamic_cast<CurrencyDrop*>(object);
    if (scrapDrop != nullptr) {
        scrapDrop->scrapAmt = m_scrapAmt;
    }
    //TODO: Play a sound
}
