#include "AbstractEnemy.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"
#include <random>
AbstractEnemy::AbstractEnemy(float health, float damage, float speed, const Vector2& position, eSprite spriteType, float scrapAmt)
    : LivingEntity(health, damage, speed, position, spriteType) {
    m_scrapAmt = scrapAmt;
    m_pObjectManager->addEnemy(this);
    team = teams::PREY;
    facingDir = Vector2(0.0, 1.0);
    //dropstuff(1);
}

AbstractEnemy::~AbstractEnemy() {
    for (Behavior* behavior : behaviors) {
        delete behavior;
    }
    behaviors.clear();
}

void AbstractEnemy::createShape() {
    bodyId = b2CreateBody(worldId, &bodyDef);
    b2Circle circle = { {0, 0}, 50.0*m_fXScale };
    b2ShapeDef shapeDef = b2DefaultShapeDef();
    shapeDef.filter.categoryBits = collisionTypes::Enemies;
    shapeDef.filter.maskBits = collisionTypes::Enviornment | collisionTypes::Enemies | collisionTypes::PlayerLayer | collisionTypes::FriendlyProjectiles;
    b2CreateCircleShape(bodyId, &shapeDef, &circle);
    shapeCreated = true;
}

void AbstractEnemy::onDeath() {
    dropstuff(2);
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

void AbstractEnemy::dropBattery() {
    //Drop battery at position
    CObject* object = m_pObjectManager->createPickup(eGameObjects::Battery, m_vPos);
    BatteryDrop* batteryDrop = dynamic_cast<BatteryDrop*>(object);
}
void AbstractEnemy::dropstuff(int count) {
    for (int i = 0; i < count; i++) {

        if (rand() % 10 <= 2) {
            contents.push_back(eGameObjects::SpeedUp);
        }
        else if (rand() % 10 <= 3) {
            dropHealth();
        }
        else {
			dropBattery();
        }
    }
    dropScrap();
}
void AbstractEnemy::dropHealth() {
    //Drop battery at position
    CObject* object = m_pObjectManager->createPickup(eGameObjects::HealingPot, m_vPos);
    BatteryDrop* batteryDrop = dynamic_cast<BatteryDrop*>(object);
}