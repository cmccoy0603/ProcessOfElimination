#pragma once

#include "LivingE.h"
#include "GameDefines.h"
#include "list"
#include "Behavior.h"
#include "EventTimer.h"

class AbstractEnemy : public LivingEntity {
public:
    AbstractEnemy(float health, float damage, float speed, const Vector2& position, eSprite spriteType, float scrapAmt, float recuperateTime = 0.5f);
    ~AbstractEnemy();

    void move();
    virtual void onDeath();
    void dropScrap();
    void dropBattery();
    void dropstuff(int count);
    void createShape();
	void dropHealth();
	void dropEnergy();
protected:
    float m_scrapAmt;
    list<Behavior*> behaviors;
    Vector2 facingDir;
    float rotationSpeed = 2.5;    // speed that the enemy rotates when moving
    float rotationOffset = 0.25;
    bool lockRotation = false;
    bool isMelee = false;
    int setcontents = 0;
    virtual void CollisionResponse(CObject*);
private:
    vector<eGameObjects> contents;
    bool AIEnabled = true;
    //bool isMelee = false;
    float recuperateTime;
    LEventTimer * recuperateTimer = nullptr; ///< Frame event timer.
    Vector2 randomNearbyPos();

};