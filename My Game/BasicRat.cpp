#include "BasicRat.h"
#include "ComponentIncludes.h"
#include "Player.h"

BasicRat::BasicRat(const Vector2& pos)
    : AbstractEnemy(15, 5, 150, pos, eSprite::Frog, 1) {
    m_fXScale = 1.25;
    m_fYScale = 1.25;

    
    defaultTint = XMFLOAT4(2, 2, 2, 1.0f);
    m_f4Tint = defaultTint;
    

    //Add linear shoot
    Behavior* newBehavior = new LinearShoot(.75f, 0, 240, 5, this, projectileTypes::Green);
    newBehavior->AddCondition([&]() {return m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) < 600 && isBursting; });
    newBehavior->SetTarget([&]() {return m_pPlayer->m_vPos; });
    behaviors.push_back(newBehavior);

    //Start
    OperationBehavior* startFiring = new OperationBehavior(5.0f, 0, this, ([&]() {
        isBursting = true;}));
    behaviors.push_back(startFiring);

    //Stop (Shoots for 5 seconds, then waits for 5 seconds, then fires for three seconds)
    OperationBehavior* stopFiring = new OperationBehavior(3.0f, 0, this, ([&]() {
        isBursting = false; }));
    stopFiring->AddCondition([&]() { return isBursting; });
    behaviors.push_back(stopFiring);

    //Testing stayInRange behavior
    Behavior* stayInRange = new StayInRangeBehavior(250, 150, 800, this);
    stayInRange->SetTarget([&]() {return m_pPlayer->m_vPos; });
    behaviors.push_back(stayInRange);
}
