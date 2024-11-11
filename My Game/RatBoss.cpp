#include "RatBoss.h"
#include "ComponentIncludes.h"
#include "Player.h"
#include <iostream>
RatBoss::RatBoss(const Vector2& pos)
    : AbstractEnemy(100, 5, 150, pos, eSprite::Rat, 5) {
    m_fXScale = 0.8;
    m_fYScale = 0.8;


    //Add linear shoot
    SniperBehavior = new LinearShoot(4, 1.0, 150, 15, this);
    //newBehavior->AddCondition([&]() {return m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) < 400; });
    SniperBehavior->SetTarget([&]() {return m_pPlayer->m_vPos; });
    // behaviors.push_back(SniperBehavior);
    // behaviors.push_back(newBehavior);


     //Add radial shoot
    radialBehavior = new RadialShoot(3.0, 1.0, 375, 5, 6, this);
    //radialBehavior->AddCondition([&]() {return m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) < 400; });
    //behaviors.push_back(radialBehavior);

    //Add shotgun shoot
    shotGunBehavior = new ShotgunShoot(2.0, 1.0, 450, 5, 3, 20, this);
    //newBehavior->AddCondition([&]() {return m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) < 400; });
    shotGunBehavior->SetTarget([&]() {return m_pPlayer->m_vPos; });
    //behaviors.push_back(shotGunBehavior);

   /* SeriesBehavior* series = new SeriesBehavior(1.0, this);
    series->addPeriods({ 2.0f, 3.0f });
    series->addBehavior(shotGunBehavior);
    series->addBehavior(radialBehavior);
    series->addBehavior(SniperBehavior);

    behaviors.push_back(series);*/

    /*
    //Just follows the player
    Behavior* followBehavior = new FollowBehavior(125, this);
    followBehavior->AddCondition([&]() {return m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) < 700 && m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) > 300; });
    followBehavior->SetTarget([&]() {return m_pPlayer->m_vPos; });
    behaviors.push_back(followBehavior);
    */

    //Testing stayInRange behavior
  /*  Behavior* stayInRange = new StayInRangeBehavior(175, 150, 800, this);
    stayInRange->SetTarget([&]() {return m_pPlayer->m_vPos; });
    behaviors.push_back(stayInRange);
    */

    SeriesBehavior* firstphase = new SeriesBehavior(1.0, this);
    firstphase->addPeriods({ 2.0f, 3.0f });
    firstphase->addBehavior(shotGunBehavior);
    firstphase->addBehavior(radialBehavior);
    firstphase->AddCondition([&]() { return m_health > 50; });
    behaviors.push_back(firstphase);
    Behavior* stayClose = new StayInRangeBehavior(175, 150, 800, this);
    stayClose->SetTarget([&]() {return m_pPlayer->m_vPos; });
    stayClose->AddCondition([&]() { return m_health > 50; });
    behaviors.push_back(stayClose);


    
    SeriesBehavior* series = new SeriesBehavior(1.0, this);
    series->addPeriods({ 2.0f, 3.0f });
    series->addBehavior(radialBehavior);
    series->addBehavior(SniperBehavior);
    series->AddCondition([&]() { return m_health <= 50; });
    behaviors.push_back(series);
    Behavior* stayInRange = new StayInRangeBehavior(175, 350, 1600, this);
    stayInRange->SetTarget([&]() {return m_pPlayer->m_vPos; });
    stayInRange->AddCondition([&]() { return m_health <= 50; });
    behaviors.push_back(stayInRange);


}
//void RatBoss::takeDamage(float amount) {
//    LivingEntity::takeDamage(amount); // Call base class method
//    UpdateBehaviors(); // Update behaviors based on new health
//    cout << m_health << endl;
//}
//void RatBoss::UpdateBehaviors() {
//     // Clear existing behaviors
//  
//    cout << m_health << endl;
//    if (m_health >= 50) {
//        SeriesBehavior* series = new SeriesBehavior(1.0, this);
//        series->addPeriods({ 2.0f, 3.0f });
//        series->addBehavior(shotGunBehavior);
//        series->addBehavior(radialBehavior);
//        behaviors.push_back(series);
//
//        Behavior* stayInRange = new StayInRangeBehavior(175, 150, 800, this);
//        stayInRange->SetTarget([&]() { return m_pPlayer->m_vPos; });
//        behaviors.push_back(stayInRange);
//    }
//    else {
//
//        behaviors.clear();
//        
//        SeriesBehavior* series = new SeriesBehavior(1.0, this);
//        series->addPeriods({ 2.0f, 3.0f });
//        series->addBehavior(radialBehavior);
//        series->addBehavior(SniperBehavior);
//        behaviors.push_back(series);
//
//        Behavior* stayInRange = new StayInRangeBehavior(175, 350, 1600, this);
//        stayInRange->SetTarget([&]() { return m_pPlayer->m_vPos; });
//        behaviors.push_back(stayInRange);
//    }
//}
//
