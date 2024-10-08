#include "TestEnemy.h"
#include "ComponentIncludes.h"
#include "Player.h"

TestEnemy::TestEnemy(const Vector2& pos)
    : AbstractEnemy(25, 5, 150, pos, eSprite::LogoSprite, 5, moveType::Stationary) {
    m_fXScale = 0.45;
    m_fYScale = 0.45;

    /*
    //Add linear shoot
    Behavior* newBehavior = new LinearShoot(1,1.0, 400, this);
    //newBehavior->AddCondition([&]() {return m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) < 400; });
    newBehavior->SetTarget([&]() {return m_pPlayer->m_vPos; });
    behaviors.push_back(newBehavior);
    */

    //Add radial shoot
    Behavior* radialBehavior = new RadialShoot(1, 1.5, 375, 6, this);
    //radialBehavior->AddCondition([&]() {return m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) < 400; });
    behaviors.push_back(radialBehavior);

    //Add shotgun shoot
    Behavior* shotGunBehavior = new ShotgunShoot(1, 1.0, 450, 4, 20, this);
    //newBehavior->AddCondition([&]() {return m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) < 400; });
    shotGunBehavior->SetTarget([&]() {return m_pPlayer->getNearestSegment(m_vPos)->m_vPos; });
    behaviors.push_back(shotGunBehavior);

    //Just follows the player
    Behavior* followBehavior = new FollowBehavior(125, this);
    followBehavior->AddCondition([&]() {return m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) < 700 && m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) > 300; });
    followBehavior->SetTarget([&]() {return m_pPlayer->m_vPos; });
    behaviors.push_back(followBehavior);

    Behavior* notFollow = new RunAwayBehavior(100, this);
    notFollow->AddCondition([&]() {return m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) < 300 && !(m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) > 300); });
    notFollow->SetTarget([&]() {return m_pPlayer->m_vPos; });
    behaviors.push_back(notFollow);
}
