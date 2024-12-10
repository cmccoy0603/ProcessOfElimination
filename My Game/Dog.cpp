#include "Dog.h"
#include "Player.h"
#include <Sound.h>
#include <Timer.h>
#include <Random.h>
#include "ObjectManager.h"

Dog::Dog(const Vector2& pos) : LivingEntity(50, 2.5f, 200, pos, eSprite::Dog) {
    //Its on the snakes team
    team = teams::SNAKE;
    facingDir = Vector2(0.0, 1.0);
    facingTarget = m_pPlayer->m_vPos;

    m_fXScale = 1.25f;
    m_fYScale = 1.25f;

    //Set up the timer to allow for a cooldown for attacking
    m_pFrameEvent = new LEventTimer(1.0f, .5f);

    //Add behaviors
    //Follow the player around
    Behavior* stayInRange = new StayInRangeBehavior(275, 30, 800, this);
    stayInRange->AddCondition([&]() { return phase == currBehavior::CHILL; });
    stayInRange->SetTarget([&]() { return facingTarget; });
    behaviors.push_back(stayInRange);

    //Update set target (for rotation)
    Behavior* targetPlayer = new OperationBehavior(2.5f, 1.0f, this, ([&]() {
        facingTarget = m_pPlayer->m_vPos;
        }));
    targetPlayer->AddCondition([&]() { return phase == currBehavior::CHILL; });
    behaviors.push_back(targetPlayer);

    //Stop following the player and go to attack!
    Behavior* stopPlayer = new OperationBehavior(12.5f, 0.0, this, ([&]() {
        if (m_pObjectManager->getEnemyListSize() <= 0) {
            return;
        }
        phase = currBehavior::ATTACK;
        }));
    stopPlayer->AddCondition([&]() { return phase == currBehavior::CHILL; });

    behaviors.push_back(stopPlayer);

    //Attack an enemy
    Behavior* attack = new FollowBehavior(400, this);
    attack->AddCondition([&]() { return phase == currBehavior::ATTACK; });
    attack->SetTarget([&]() { 
        return facingTarget;
        });
    behaviors.push_back(attack);

    //Update set target (for where it moves and attacks)
    Behavior* targetEnemy = new OperationBehavior(1.0f, 1.0f, this, ([&]() {
        AbstractEnemy* closestEnemy = m_pObjectManager->getClosestEnemy(m_vPos);
        facingTarget = closestEnemy == nullptr ? m_pPlayer->m_vPos : closestEnemy->m_vPos;
        }));
    targetEnemy->AddCondition([&]() { return phase == currBehavior::ATTACK; });

    behaviors.push_back(targetEnemy);

    //Update so the enemy stops attacking
    Behavior* stopEnemy = new OperationBehavior(4.5f, 0, this, ([&]() {
        phase = currBehavior::CHILL;
        }));
    stopEnemy->AddCondition([&]() { return phase == currBehavior::ATTACK; });

    behaviors.push_back(stopEnemy);

    //Also check to see if the enemy is within the range. So it doesn't freak out
    Behavior* stopEnemyTwo = new OperationBehavior(0.25f, 0, this, ([&]() {
        if (m_vPos.Distance(m_vPos, facingTarget) < 16) {
            phase = currBehavior::CHILL;
        }
        }));
    stopEnemyTwo->AddCondition([&]() { return phase == currBehavior::ATTACK; });

    behaviors.push_back(stopEnemyTwo);

    //Teleport to the player
    Behavior* teleportPlayer = new OperationBehavior(0, 0, this, ([&]() {
        teleportToPlayer();
        }));
    teleportPlayer->AddCondition([&]() { return m_vPos.Distance(m_vPos, m_pPlayer->m_vPos) > 900; });

    behaviors.push_back(teleportPlayer);

    //Bark occasionally
    Behavior* barkBehavior = new OperationBehavior(5.0f, 2.5f, this, ([&]() {
        int rand = m_pRandom->randn(0, 2);
        switch (rand) {
            case 0:
                m_pAudio->play(eSound::DogBark0, 1.5f);
                break;
            case 1:
                m_pAudio->play(eSound::DogBark1, 1.25f);
                break;
            case 2:
                m_pAudio->play(eSound::DogBark2, 1.25f);
                break;
        }
         }));

    behaviors.push_back(barkBehavior);

}

//Clean up clean up
Dog::~Dog() {
    for (Behavior* behavior : behaviors) {
        delete behavior;
    }
    behaviors.clear();
}

void Dog::createShape() {
    bodyId = b2CreateBody(worldId, &bodyDef);

    float w, h;
    m_pRenderer->GetSize(eSprite::Dog, w, h);

    b2Polygon wallBox = b2MakeBox(w, h);
    b2ShapeDef shapeDef = b2DefaultShapeDef();

    shapeDef.filter.categoryBits = collisionTypes::PlayerLayer;
    shapeDef.filter.maskBits = collisionTypes::PlayerLayer | collisionTypes::Enemies | collisionTypes::EnemyProjectiles | collisionTypes::Environment | collisionTypes::ActivePath;

    b2CreatePolygonShape(bodyId, &shapeDef, &wallBox);

    shapeCreated = true;
}

void Dog::onDeath() {
    //Whine
    m_pAudio->play(eSound::DogWhine);

    //Become disabled
    isDisabled = true;
    bodyDef.isEnabled = false;  ///<Disable collisions

}

void Dog::move() {
    //If its AI is disabled don't bother moving it
    if (isDisabled) {
        return;
    }

    //Tick all of the behaviors (Oh boy)
    for (auto i = behaviors.begin(); i != behaviors.end(); i++) {
        (*i)->BehaviorTrigger();
    }

    //Check the attack timer!
    if (hasAttacked && m_pFrameEvent->Triggered()) {
        hasAttacked = false;
    }

    LivingEntity::move();

    //Rotate the dog to whatever its target is
    float angleDiff = GetRadiansBetween(facingDir, facingTarget - m_vPos); //angle between current direction and desired direction
    if (abs(angleDiff) > 0.1) {
        if (signbit(angleDiff)) {
            facingDir = RotateVector(facingDir, rotationSpeed * m_pTimer->GetFrameTime()); //rotate counterclockwise
        }
        else {
            facingDir = RotateVector(facingDir, -rotationSpeed * m_pTimer->GetFrameTime());    //rotate clockwise
        }
    }

    m_fRoll = atan2(facingDir.y, facingDir.x);  //set the sprites rotation to match (box2d should be updated in the CObject update function (or maybe not idk))
}

void Dog::CollisionResponse(CObject* obj) {
    LivingEntity::CollisionResponse(obj);

    //Also do collision damage
    //If its hitting the player do some contact damage
    AbstractEnemy* enemy = dynamic_cast<AbstractEnemy*>(obj);
    if (enemy == nullptr) {
        return;
    }

    //Attack if you can
    if (!hasAttacked) {
        enemy->takeDamage(m_damage);
        hasAttacked = true;
    }
}

//This function teleports the dog to the players location
void Dog::teleportToPlayer() {
    m_vPos = m_pPlayer->m_vPos;
    b2Vec2 b2Pos = { m_vPos.x, m_vPos.y };
    b2Rot rot = b2Body_GetRotation(bodyId);
    b2Body_SetTransform(bodyId, b2Pos, rot);
}

void Dog::Enable() {
    m_pDog->isDisabled = false;
    bodyDef.isEnabled = true;
    m_pDog->heal(25);
}