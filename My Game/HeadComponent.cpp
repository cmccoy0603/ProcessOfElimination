/// \file HeadComponent.cpp

#include "HeadComponent.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"

HeadComponent::HeadComponent(const Vector2& pos, float cooldown, float damage, float speed, projectileTypes projType) :
    Player(pos) {
    this->cooldown = cooldown;
    this->damage = damage;
    this->speed = speed;
    isAuto = true;
    type = projType;
    totalTime = 0;
} //constructor

void HeadComponent::move() {
    Player::move();

    trigger();

} //move

//Determine if the component should "shoot"
void HeadComponent::trigger() {
    if (!isAuto) {
        return;
    }
    totalTime += m_pTimer->GetFrameTime();

    //See if the cooldown and totaltime are within an acceptable range
    if ((cooldown - totalTime) < .005) {
        totalTime = 0;
        shoot(getTarget());
    }
}

void HeadComponent::draw() {
    Player::draw();
}

void HeadComponent::shoot(float degrees) {

    if (degrees == NULL) {
        return;
    }
    //Find the target
    float degreesToTarget = XMConvertToDegrees(degrees);
    float startDeg = degreesToTarget - 15;
    //Find the gap between each shot
    Vector2 velocity;
    //Shoot all of the shots
    for (int i = 0; i < 3; i++) {
        Projectile* proj = m_pObjectManager->createProjectile(eGameObjects::Projectile, m_vPos, this);

        //Get the radians of the current 
        float rads = XMConvertToRadians(startDeg + (15 * i));

        Vector2 velocity = Vector2(cosf(rads), sinf(rads));
        velocity.Normalize();
        proj->m_direction = velocity;
        proj->m_speed = speed;
        proj->m_damage = damage;
    }
}

float HeadComponent::getTarget() {
    //Get the mouse pos
    //Call the function to get the degree diff between two points
    return GetRadians(Vector2::Zero, moveDirection);
}
