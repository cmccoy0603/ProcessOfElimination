#pragma once
#include "LivingE.h"
#include "Behavior.h"
#include "EventTimer.h"
#include "AbstractEnemy.h"

enum currBehavior {
    CHILL,
    ATTACK
};

class Dog :
    public LivingEntity
{
public:
    Dog(const Vector2& pos);
    ~Dog();
    void move();
    void onDeath(); ///<Disable the dog
    void createShape();
    bool isDisabled = false;        ///<Keeps track if the dog is currently disabled
    void teleportToPlayer();        ///<Teleports to the player (we're winning)
    void Enable();
protected:
    list<Behavior*> behaviors;    ///<We steal all of this from abstract enemy... Yeah
    Vector2 facingDir;
    Vector2 facingTarget;
    float rotationSpeed = 5.0;    // speed that the enemy rotates when moving
    float rotationOffset = 0.25;

    currBehavior phase = currBehavior::CHILL;

    void CollisionResponse(CObject*);
private:
    LEventTimer* m_pFrameEvent = nullptr; ///< Frame event timer.
    bool hasAttacked = false;
};

