#include "Bird.h"
#include "ComponentIncludes.h"
#include "Player.h"

Bird::Bird(const Vector2& pos)
    : AbstractEnemy(125.0f, 5, 150, pos, eSprite::Bird, 10) {

    m_fXScale = 1.25f;
    m_fYScale = 1.25f;

    lockRotation = true;

    maxFloat = std::numeric_limits<float>::max();

    //Add linear shoot
    Behavior* newBehavior = new ShotgunShoot(.5f, 0, 425, 15, 6, 25, this, projectileTypes::Feather);
    newBehavior->AddCondition([&]() {return m_vPos.Distance(m_pPlayer->m_vPos, m_vPos) < 600 && isBursting; });
    //Set the target so its directions (top, left, right, bottom) of the enemy
    newBehavior->SetTarget([&]() { 
        if (true) {
            firstShot = false;
            Vector2 closestShot;
            int shotIndex = 0;
            float closestDistance = maxFloat;
            for (int index = 0; index < directions.size(); index++) {
                Vector2 updatedPos = m_vPos + directions.at(index);
                float temp = updatedPos.Distance(updatedPos, m_pPlayer->m_vPos);
                if (temp < closestDistance) {
                    closestShot = updatedPos;
                    closestDistance = temp;
                    shotIndex = index;
                }
            }
            i = (shotIndex + 1) % directions.size();
            return closestShot;
        }
        Vector2 pos = m_vPos + directions[i];
        i = (i + 1) % directions.size();
        return pos; });
    behaviors.push_back(newBehavior);

    //Start
    OperationBehavior* startFiring = new OperationBehavior(4.0f, 0, this, ([&]() {
        isBursting = true;
        firstShot = true; }));
    behaviors.push_back(startFiring);

    //Stop (Shoots for 5 seconds, then waits for 5 seconds, then fires for three seconds)
    OperationBehavior* stopFiring = new OperationBehavior(2.5f, 0, this, ([&]() {
        isBursting = false; }));
    stopFiring->AddCondition([&]() { return isBursting; });
    behaviors.push_back(stopFiring);

    //Testing stayInRange behavior
    Behavior* stayInRange = new StayInRangeBehavior(400, 150, 900, this);
    stayInRange->SetTarget([&]() {return m_pPlayer->m_vPos; });
    behaviors.push_back(stayInRange);
}
