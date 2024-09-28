/// \file HeadComponent.cpp

#include "AutoTurret.h"
#include "ComponentIncludes.h"

AutoTurret::AutoTurret(const Vector2& pos, float cooldown, float damage, float speed, projectileTypes projType) :
    TurretComponent(pos, cooldown, damage, speed, projType) {
} //constructor

void AutoTurret::move() {
    TurretComponent::move();

} //move

//Determine if the component should "shoot"
void AutoTurret::trigger(float elapsed) {
    TurretComponent::trigger(elapsed);
}

void AutoTurret::shoot(float degrees) {
    TurretComponent::shoot(degrees);
}

float AutoTurret::getTarget() {
    //Get a enemy? Closeby or something idk. This will have to use the Object manager or something
    //TODO: Actually add this when enemies are working.
    TurretComponent::getTarget();
}
