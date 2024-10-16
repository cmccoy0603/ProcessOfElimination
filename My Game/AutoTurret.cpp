/// \file HeadComponent.cpp

#include "AutoTurret.h"
#include "ComponentIncludes.h"
#include "AbstractEnemy.h"
#include "ObjectManager.h"

AutoTurret::AutoTurret(const Vector2& pos, float cooldown, float damage, float speed, projectileTypes projType) :
    TurretComponent(pos, cooldown, damage, speed, projType) {
} //constructor

void AutoTurret::move() {
    TurretComponent::move();

} //move

//Determine if the component should "shoot"
void AutoTurret::trigger() {
    TurretComponent::trigger();
}

void AutoTurret::shoot(float degrees) {
    TurretComponent::shoot(degrees);
}

float AutoTurret::getTarget() {
    //Get a enemy? Closeby or something idk. This will have to use the Object manager or something
    AbstractEnemy* enemy = m_pObjectManager->getRandomEnemy();
    if (enemy == nullptr) {
        return NULL;
    }
    //Get the vector to the enemy from the position
    Vector2 to = enemy->m_vPos - m_vPos;
    to.Normalize();
    //Also get the direction the segment is facing
    Vector2 facingDir = GetNextVec();
    facingDir.Normalize();
    //Get the dot product between them
    float dotProduct = facingDir.Dot(to);
    //Make sure it doesn't break acos
    dotProduct = std::clamp(dotProduct, -1.0f, 1.0f);
    float angleRad = acosf(dotProduct);
    float angleDegree = XMConvertToDegrees(angleRad);

    printf("Facing Vector %.2f x %.2f y. At %.2f degrees or %.2f radians\n", facingDir.x, facingDir.y, angleDegree, angleRad);

    float targetDeg = NULL;
    for (vector<float> angleRange : validAngles) {
        if (angleRange.at(0) <= angleDegree && angleDegree <= angleRange.at(1)) {
            targetDeg = GetRadians(m_vPos, enemy->m_vPos);
        }
    }
    return targetDeg;
}
