#include "SniperE.h"
#include "ComponentIncludes.h"
#include "Player.h"

SniperE::SniperE(const Vector2& pos)
    : AbstractEnemy(25, 5, 150, pos, eSprite::LogoSprite, 5) {
    m_fXScale = 0.40;
    m_fYScale = 0.40;

    
    //Add linear shoot
    Behavior* SniperBehavior = new LinearShoot(4,1.0, 150, this);
    //newBehavior->AddCondition([&]() {return m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) < 400; });
    SniperBehavior->SetTarget([&]() {return m_pPlayer->m_vPos; });
    behaviors.push_back(SniperBehavior);
    

    //Add radial shoot
   // Behavior* radialBehavior = new RadialShoot(3.0, 1.0, 375, 6, this);
    //radialBehavior->AddCondition([&]() {return m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) < 400; });
    //behaviors.push_back(radialBehavior);

    //Add shotgun shoot
    //Behavior* shotGunBehavior = new ShotgunShoot(2.0, 1.0, 450, 3, 20, this);
    //newBehavior->AddCondition([&]() {return m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) < 400; });
    //shotGunBehavior->SetTarget([&]() {return m_pPlayer->getNearestSegment(m_vPos)->m_vPos; });
    //behaviors.push_back(shotGunBehavior);

    //SeriesBehavior* series = new SeriesBehavior(1.0, this);
    //series->addPeriods({ 2.0f, 3.0f });
    //series->addBehavior(SniperBehavior);
    ////series->addBehavior(radialBehavior);
    //behaviors.push_back(series);

    
    //Just follows the player
    //Behavior* followBehavior = new FollowBehavior(125, this);
    //followBehavior->AddCondition([&]() {return m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) < 700 && m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) > 300; });
    //followBehavior->SetTarget([&]() {return m_pPlayer->m_vPos; });
    //behaviors.push_back(followBehavior);
    

   // Testing stayInRange behavior
   Behavior* stayInRange = new StayInRangeBehavior(175, 350,1600, this);
   stayInRange->SetTarget([&]() {return m_pPlayer->m_vPos; });
   behaviors.push_back(stayInRange);
}
