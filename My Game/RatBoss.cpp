#include "RatBoss.h"
#include "ComponentIncludes.h"
#include "Player.h"
#include <iostream>
RatBoss::RatBoss(const Vector2& pos)
    : AbstractBoss(250, 5, 150, pos, eSprite::Rat, 5) {
    m_fXScale = 0.8;
    m_fYScale = 0.8;


    //Add linear shoot
    SniperBehavior = new LinearShoot(1.25, 1.0, 560, 30, this, projectileTypes::BigPiercing);
    //newBehavior->AddCondition([&]() {return m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) < 400; });
    SniperBehavior->SetTarget([&]() {return m_pPlayer->m_vPos; });
    


     //Add radial shoot
    radialBehavior = new RadialShoot(3.0, 1.0, 375, 10, 6, 0, this);
   

    //Add shotgun shoot
    shotGunBehavior = new ShotgunShoot(2.0, 1.0, 450, 15, 3, 20, this);
    
    shotGunBehavior->SetTarget([&]() {return m_pPlayer->m_vPos; });
    
    Behavior* spiralShoot = new SpiralShoot(0.1, 0.01, 500, 10, this, projectileTypes::Basic, 35.0f);
    spiralShoot->AddCondition([&]() {return isFiring; });
    spiralShoot->SetTarget([&]() {
        return firePos; });
    behaviors.push_back(spiralShoot);

    //Start firing if the enemy is within a certain range
    OperationBehavior* startFiring = new OperationBehavior(0, 0, this, ([&]() {
        isFiring = true;
        firePos = m_pPlayer->m_vPos;
        lockRotation = false; }));
    startFiring->AddCondition([&]() { return !isFiring && !isCooldown; });
    startFiring->AddCondition([&]() { return m_vPos.Distance(m_vPos, m_pPlayer->m_vPos) < 500; });
    behaviors.push_back(startFiring);

    OperationBehavior* stopFiring = new OperationBehavior(3, 0, this, ([&]() { isFiring = false; lockRotation = false; }));
    stopFiring->AddCondition([&]() { return isFiring; });
    behaviors.push_back(stopFiring);

    OperationBehavior* startCooldown = new OperationBehavior(0, 0, this, ([&]() {
        isCooldown = true;
        }));
    startCooldown->AddCondition([&]() { return !isFiring && !isCooldown; });
    behaviors.push_back(startCooldown);

    OperationBehavior* stopCooldown = new OperationBehavior(1.15, 0, this, ([&]() {
        isCooldown = false;
        }));
    stopCooldown->AddCondition([&]() { return isCooldown; });
    behaviors.push_back(stopCooldown);

    //Testing stayInRange behavior
    //Behavior* stayInRange = new StayInRangeBehavior(275, 50, 800, this);
    //stayInRange->SetTarget([&]() {return m_pPlayer->m_vPos; });
    //stayInRange->AddCondition([&]() {return !isFiring; });
    //behaviors.push_back(stayInRange);
    //spiralShoot->AddCondition([&]() { return m_health > 50; });
    //behaviors.push_back(spiralShoot);

    SeriesBehavior* firstphase = new SeriesBehavior(1.0, this);
    firstphase->addPeriods({ .5f, .75f });
    firstphase->addBehavior(shotGunBehavior);
    firstphase->addBehavior(radialBehavior);
    firstphase->AddCondition([&]() { return m_health > 50; });
    behaviors.push_back(firstphase);
    Behavior* stayClose = new StayInRangeBehavior(175, 150, 800, this);
    stayClose->SetTarget([&]() {return m_pPlayer->m_vPos; });
    stayClose->AddCondition([&]() { return m_health > 50; });
    behaviors.push_back(stayClose);


    
    SeriesBehavior* series = new SeriesBehavior(1.0, this);
    series->addPeriods({ .35f, 1.0f });
    series->addBehavior(radialBehavior);
    series->addBehavior(SniperBehavior);
    series->AddCondition([&]() { return m_health <= 50; });
    behaviors.push_back(series);
    Behavior* stayInRange = new StayInRangeBehavior(175, 350, 1600, this);
    stayInRange->SetTarget([&]() {return m_pPlayer->m_vPos; });
    stayInRange->AddCondition([&]() { return m_health <= 50; });
    behaviors.push_back(stayInRange);


}

