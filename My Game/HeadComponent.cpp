/// \file HeadComponent.cpp

#include "HeadComponent.h"
#include "ComponentIncludes.h"

HeadComponent::HeadComponent(const Vector2& pos, float cooldown, float damage, float speed, projectileTypes projType) :
    TurretComponent(pos, cooldown, damage, speed, projType) {
} //constructor

void HeadComponent::move() {
    TurretComponent::move();

} //move

//Determine if the component should "shoot"
void HeadComponent::trigger(float elapsed) {
    TurretComponent::trigger(elapsed);
}

void HeadComponent::shoot(float degrees) {
    TurretComponent::shoot(degrees);
}

float HeadComponent::getTarget() {
    //Get the mouse pos
    //Call the function to get the degree diff between two points
    return getDegrees(m_vPos, *m_mousePos);
}
