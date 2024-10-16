#include "AbstractEnemy.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"

AbstractEnemy::AbstractEnemy(float health, float damage, float speed, const Vector2& position, eSprite spriteType, float scrapAmt)
    : LivingEntity(health, damage, speed, position, spriteType) {
    m_scrapAmt = scrapAmt;
    m_pObjectManager->addEnemy(this);
    team = teams::PREY;
}

AbstractEnemy::~AbstractEnemy() {
    for (Behavior* behavior : behaviors) {
        delete behavior;
    }
    behaviors.clear();
}

void AbstractEnemy::onDeath() {
    LivingEntity::onDeath();
    //TODO: Drop scrap at this position
    dropScrap();
}

void AbstractEnemy::move() {
	LivingEntity::move();

    //Tick all of the behaviors
    for (auto i = behaviors.begin(); i != behaviors.end(); i++) {
        (*i)->BehaviorTrigger();
    }
    LivingEntity::move();
}

void AbstractEnemy::dropScrap() {
    //Drop scrap at position
    CObject* object = m_pObjectManager->create(eGameObjects::Scrap, m_vPos);
    CurrencyDrop* scrapDrop = dynamic_cast<CurrencyDrop*>(object);
    if (scrapDrop != nullptr) {
        scrapDrop->scrapAmt = m_scrapAmt;
    }
    //TODO: Play a sound
}
