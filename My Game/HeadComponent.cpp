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
    /*
    for (auto i : segmentList) {
        i->move();
    }
    */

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
    //Spawn projectile
    Projectile* proj = dynamic_cast<Projectile*>(m_pObjectManager->create(eGameObjects::Projectile, m_vPos));
    Vector2 velocity(cos(degrees), sin(degrees));
    velocity.Normalize();
    proj->m_direction = velocity;
    proj->m_speed = speed;
    proj->m_damage = damage;
}

float HeadComponent::getTarget() {
    //Get the mouse pos
    //Call the function to get the degree diff between two points
    return GetRadians(Vector2::Zero, nextVec);
}
