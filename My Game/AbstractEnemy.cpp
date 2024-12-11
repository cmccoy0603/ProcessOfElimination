#include "AbstractEnemy.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"
#include <random>
#include <Sound.h>
#include "ParticleManager.h"

AbstractEnemy::AbstractEnemy(float health, float damage, float speed, const Vector2& position, eSprite spriteType, float scrapAmt, float recuperateTime)
    : LivingEntity(health, damage, speed, position, spriteType) {
    this->recuperateTime = recuperateTime;
    m_scrapAmt = scrapAmt;
    m_pObjectManager->addEnemy(this);
    team = teams::PREY;
    facingDir = Vector2(0.0, 1.0);

   

    recuperateTimer = new LEventTimer(recuperateTime, .15f);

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
    shapeDef.filter.maskBits = collisionTypes::Environment | collisionTypes::Enemies | collisionTypes::PlayerLayer | collisionTypes::FriendlyProjectiles;
    b2CreateCircleShape(bodyId, &shapeDef, &circle);
    shapeCreated = true;
}

void AbstractEnemy::onDeath() {

    dropstuff(1);

   
    //Burst
    m_pAudio->play(eSound::Burst, Vector2::Zero);
    m_pParticleManager->PlaySplat(m_vPos);

    LivingEntity::onDeath();
}

void AbstractEnemy::move() {
    //If its AI is disabled don't bother moving it
    if (!AIEnabled) {

        //Give it a brief time of having no ai
        if (recuperateTimer && recuperateTimer->Triggered()) {
            AIEnabled = true;
        }

        return;
    }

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
    //A chance to not drop scrap at all
    if (m_pRandom->randn(1, 10) > 7) {
        return;
    }
    //Drop scrap at position
    int scrapDropAmt = m_pRandom->randn(1, m_scrapAmt);
    for (int i = 0; i < scrapDropAmt; i++) {
        CObject* object = m_pObjectManager->createPickup(eGameObjects::Scrap, randomNearbyPos());
    }
}

void AbstractEnemy::dropBattery() {
    //Drop battery at position
    CObject* object = m_pObjectManager->createPickup(eGameObjects::Battery, m_vPos);
    BatteryDrop* batteryDrop = dynamic_cast<BatteryDrop*>(object);
}
void AbstractEnemy::dropEnergy() {
    //Drop battery at position
    CObject* object = m_pObjectManager->createPickup(eGameObjects::EnergyPotion, m_vPos);
  
}
void AbstractEnemy::dropstuff(int count) {
    for (int i = 0; i < count; i++) {
        if (m_pRandom->randn(1, 100) <= 25) { // 50% chance to drop an item
            int itemChance = m_pRandom->randn(1, 100);
            if (itemChance <= 35) { // 40% chance for HealingPot
                dropHealth();
            }
            else if (itemChance <= 65) { // 40% chance for EnergyPotion
                dropEnergy();
            }
            else if (itemChance <= 100) { // 30% chance for Battery
                dropBattery();
            }
        }
    }
    dropScrap(); // Always drop scrap
}
void AbstractEnemy::dropHealth() {
    //Drop battery at position
    CObject* object = m_pObjectManager->createPickup(eGameObjects::HealingPot, m_vPos);
    BatteryDrop* batteryDrop = dynamic_cast<BatteryDrop*>(object);

}
void AbstractEnemy::CollisionResponse(CObject* obj) {
    LivingEntity::CollisionResponse(obj);

    //Also do collision damage
    //If its hitting the player do some contact damage
    if (obj == m_pPlayer) {
        m_pPlayer->takeDamage(m_damage);
        if (isMelee) {
            AIEnabled = false;
        }
    }

}

Vector2 AbstractEnemy::randomNearbyPos() {
    float randOffsetX = (m_pRandom->randf() * 64) - 32;  ///<Random float from [-32-32]

    float randOffsetY = (m_pRandom->randf() * 64) - 32;  ///<Random float from [-32-32]

    Vector2 newPos = m_vPos + Vector2(randOffsetX, randOffsetY);

    return newPos;
}