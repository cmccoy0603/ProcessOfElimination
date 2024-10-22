/// \file turretComponent.cpp

#include "TurretComponent.h"
#include "ComponentIncludes.h"
#include "Projectile.h"
#include "ObjectManager.h"

TurretComponent::TurretComponent(const Vector2& pos, float cooldown, float damage, float speed, projectileTypes projType) :
    SnakeComponent(pos, true, cooldown) {
    //Whatever in constructor
    m_f4Tint = Vector4(1.0, 0.5, 0.5, 1.0); //make turrets red so you can tell where they are, remove once they have unique sprites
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
    if (degrees == NULL) {
        return;
    }
    //Find the projectiles direction
    Vector2* vel = new Vector2(cos(degrees), sin(degrees));
    vel->Normalize();

    //Then spawn in the projectile and set its velocity/speed
    Projectile* proj = m_pObjectManager->createProjectile(eGameObjects::Projectile, m_vPos, this);
    proj->m_direction = *vel;
    proj->m_speed = projSpeed;
    proj->m_damage = damage;
}

float TurretComponent::getTarget() {
    return SnakeComponent::getTarget();
}
