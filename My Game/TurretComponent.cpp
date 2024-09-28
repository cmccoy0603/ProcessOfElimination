/// \file turretComponent.cpp

#include "TurretComponent.h"
#include "ComponentIncludes.h"

TurretComponent::TurretComponent(const Vector2& pos, float cooldown, float damage, float speed, projectileTypes projType) :
    SnakeComponent(pos, true, cooldown) {
    //Whatever in constructor
    this->damage = damage;
    projectile = projType;
    projSpeed = speed;
} //constructor

void TurretComponent::move() {
    SnakeComponent::move();

} //move

//Determine if the component should "shoot"
void TurretComponent::trigger() {
    SnakeComponent::trigger();
}

void TurretComponent::shoot(float degrees) {
    //Find the projectiles direction
    float rads = XMConvertToRadians(degrees);
    Vector2* vel = new Vector2(cos(rads), sin(rads));
    vel->Normalize();

    //TODO: Add this
    //Then spawn in the projectile and set its velocity/speed
    //However we want to do that
}

float TurretComponent::getTarget() {
    return SnakeComponent::getTarget();
}
