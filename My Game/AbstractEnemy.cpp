#include "AbstractEnemy.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"

AbstractEnemy::AbstractEnemy(float health, float damage, float speed, const Vector2& position, eSprite spriteType, float scrapAmt, moveType type)
    : LivingEntity(health, damage, speed, position, spriteType) {
    m_scrapAmt = scrapAmt;
    this->type = type;
    m_pObjectManager->addEnemy(this);
}

AbstractEnemy::~AbstractEnemy() {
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
    /*
    switch (type) {
        case moveType::Moving:
            break;
        case moveType::Stationary:
            break;
    }
    */
    LivingEntity::move();
}

void AbstractEnemy::dropScrap() {
    //Drop scrap at position... somehow
}
