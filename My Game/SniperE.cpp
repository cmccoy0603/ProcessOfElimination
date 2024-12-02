#include "SniperE.h"
#include "ComponentIncludes.h"
#include "Player.h"

SniperE::SniperE(const Vector2& pos)
    : AbstractEnemy(25, 5, 150, pos, eSprite::Rat, 5) {
    m_fXScale = 0.5;
    m_fYScale = 0.5;

    
    //Add linear shoot
    Behavior* SniperBehavior = new LinearShoot(4,1.0, 600, 15, this, projectileTypes::BigPiercing);
    //newBehavior->AddCondition([&]() {return m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) < 400; });
    SniperBehavior->SetTarget([&]() {return m_pPlayer->m_vPos; });
    behaviors.push_back(SniperBehavior);
    

   // Testing stayInRange behavior
   Behavior* stayInRange = new StayInRangeBehavior(175, 350,1600, this);
   stayInRange->SetTarget([&]() {return m_pPlayer->m_vPos; });
   behaviors.push_back(stayInRange);
}
