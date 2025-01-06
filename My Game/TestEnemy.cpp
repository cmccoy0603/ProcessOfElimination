#include "TestEnemy.h"
#include "ComponentIncludes.h"
#include "Player.h"

TestEnemy::TestEnemy(const Vector2& pos)
    : AbstractEnemy(25, 5, 150, pos, eSprite::Enemy_Snake, 3) {
    m_fXScale = 0.6;
    m_fYScale = 0.6;

    /*
    //Add linear shoot
    Behavior* newBehavior = new LinearShoot(1,1.0, 400, this);
    //newBehavior->AddCondition([&]() {return m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) < 400; });
    newBehavior->SetTarget([&]() {return m_pPlayer->m_vPos; });
    behaviors.push_back(newBehavior);
    */

    //Add radial shoot
    Behavior* radialBehavior = new RadialShoot(3.0, 1.0, 375, 8, 6, 0, this, projectileTypes::Big);
    //radialBehavior->AddCondition([&]() {return m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) < 400; });
    //behaviors.push_back(radialBehavior);

    //Add shotgun shoot
    Behavior* shotGunBehavior = new ShotgunShoot(2.0, 1.0, 380, 10, 3, 20, this, projectileTypes::Big);
    //newBehavior->AddCondition([&]() {return m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) < 400; });
    shotGunBehavior->SetTarget([&]() {return m_pPlayer->m_vPos; });
    //behaviors.push_back(shotGunBehavior);

    SeriesBehavior* series = new SeriesBehavior(1.0, this);
    series->addPeriods({ 2.0f, 3.0f });
    series->addBehavior(shotGunBehavior);
    series->addBehavior(radialBehavior);
    behaviors.push_back(series);

    /*
    //Just follows the player
    Behavior* followBehavior = new FollowBehavior(125, this);
    followBehavior->AddCondition([&]() {return m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) < 700 && m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) > 300; });
    followBehavior->SetTarget([&]() {return m_pPlayer->m_vPos; });
    behaviors.push_back(followBehavior);
    */

    //Testing stayInRange behavior
    Behavior* stayInRange = new StayInRangeBehavior(190, 150, 800, this);
    stayInRange->SetTarget([&]() {return m_pPlayer->m_vPos; });
    behaviors.push_back(stayInRange);
}
