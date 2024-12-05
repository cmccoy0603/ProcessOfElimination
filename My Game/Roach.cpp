#include "Roach.h"
#include "ComponentIncludes.h"
#include "Player.h"

Roach::Roach(const Vector2& pos)
    : AbstractEnemy(10, 10, 150, pos, eSprite::Enemy_Roach, 1, .25f) {
    m_fXScale = 0.6;
    m_fYScale = 0.6;

    m_f4Tint = XMFLOAT4(Colors::Red);
    defaultTint = m_f4Tint;

    isMelee = true;

    //Just follows the player
    Behavior* followBehavior = new FollowBehavior(250, this);
    followBehavior->AddCondition([&]() {return m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) < 700 && m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) > 300; });
    followBehavior->SetTarget([&]() {return m_pPlayer->m_vPos; });
    behaviors.push_back(followBehavior);
}
