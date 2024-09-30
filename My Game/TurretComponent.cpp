/// \file turretComponent.cpp

#include "TurretComponent.h"
#include "ComponentIncludes.h"
#include "Projectile.h"
#include "ObjectManager.h"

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
    Projectile* proj = dynamic_cast<Projectile*>(m_pObjectManager->create(eGameObjects::Projectile, m_vPos));
    proj->m_direction = *vel;
    proj->m_speed = projSpeed;
    proj->m_damage = damage;
}

float TurretComponent::getTarget() {
    return SnakeComponent::getTarget();
}
