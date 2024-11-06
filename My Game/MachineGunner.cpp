#include "MachineGunner.h"
#include "ComponentIncludes.h"
#include "Player.h"

MachineGun::MachineGun(const Vector2& pos)
    : AbstractEnemy(15, 5, 175, pos, eSprite::Enemy_Roach, 5) {
    m_fXScale = 0.3;
    m_fYScale = 0.3;

    //Add linear shoot
    Behavior* newBehavior = new LinearShoot(.2,.1, 400, 3, this);
    newBehavior->AddCondition([&]() {return isFiring; });
    newBehavior->SetTarget([&]() {
        return firePos; });
    behaviors.push_back(newBehavior);

    //Start firing if the enemy is within a certain range
    OperationBehavior* startFiring = new OperationBehavior(0, 0, this, ([&]() { 
        isFiring = true;
        firePos = m_pPlayer->m_vPos;
        lockRotation = true; }));
    startFiring->AddCondition([&]() { return !isFiring && !isCooldown; });
    startFiring->AddCondition([&]() { return m_vPos.Distance(m_vPos, m_pPlayer->m_vPos) < 200; });
    behaviors.push_back(startFiring);

    OperationBehavior* stopFiring = new OperationBehavior(.75, 0, this, ([&]() { isFiring = false; lockRotation = false; }));
    stopFiring->AddCondition([&]() { return isFiring; });
    behaviors.push_back(stopFiring);

    OperationBehavior* startCooldown = new OperationBehavior(0, 0, this, ([&]() {
            isCooldown = true;
        }));
    startCooldown->AddCondition([&]() { return !isFiring && !isCooldown; });
    behaviors.push_back(startCooldown);

    OperationBehavior* stopCooldown = new OperationBehavior(2, 0, this, ([&]() {
            isCooldown = false;
        }));
    stopCooldown->AddCondition([&]() { return isCooldown; });
    behaviors.push_back(stopCooldown);

    //Testing stayInRange behavior
    Behavior* stayInRange = new StayInRangeBehavior(275, 50, 800, this);
    stayInRange->SetTarget([&]() {return m_pPlayer->m_vPos; });
    stayInRange->AddCondition([&]() {return !isFiring; });
    behaviors.push_back(stayInRange);
}
