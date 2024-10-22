#include "MachineGunner.h"
#include "ComponentIncludes.h"
#include "Player.h"

MachineGunner::MachineGunner(const Vector2& pos)
    : AbstractEnemy(15, 5, 175, pos, eSprite::Rat, 5) {
    m_fXScale = 0.30;
    m_fYScale = 0.30;

    //Add linear shoot
    Behavior* newBehavior = new LinearShoot(0.15,0, 400, this);
    newBehavior->AddCondition([&]() {return isFiring; });
    newBehavior->SetTarget([&]() {
        return firePos; });
    behaviors.push_back(newBehavior);

    //Start firing if the enemy is within a certain range
    OperationBehavior* startFiring = new OperationBehavior(0, 0, this, ([&]() { 
        isFiring = true; printf("Started firing\n");
        firePos = m_pPlayer->m_vPos;
        lockRotation = true; }));
    startFiring->AddCondition([&]() { return !isFiring; });
    startFiring->AddCondition([&]() { return m_vPos.Distance(m_vPos, m_pPlayer->m_vPos) < 175; });
    behaviors.push_back(startFiring);

    OperationBehavior* stopFiring = new OperationBehavior(1.25, 0, this, ([&]() { isFiring = false; printf("Stopped firing\n"); lockRotation = false; }));
    stopFiring->AddCondition([&]() { return isFiring; });
    behaviors.push_back(stopFiring);

    //Testing stayInRange behavior
    Behavior* stayInRange = new StayInRangeBehavior(275, 50, 800, this);
    stayInRange->SetTarget([&]() {return m_pPlayer->m_vPos; });
    stayInRange->AddCondition([&]() {return !isFiring; });
    behaviors.push_back(stayInRange);
}
