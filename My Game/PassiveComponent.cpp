/// \file PassiveComponent.cpp

#include "PassiveComponent.h"
#include "ComponentIncludes.h"

PassiveComponent::PassiveComponent(const Vector2& pos, float cooldown) :
    Component(pos, true, cooldown) {
    //Whatever in constructor
    onPlace();
} //constructor

void PassiveComponent::move() {
    Component::move();

} //move

//Determine if the component should "shoot"
void PassiveComponent::trigger(float elapsed) {
    Component::trigger(elapsed);
}

void PassiveComponent::shoot(float degrees) {
    Component::shoot(degrees);
    //Pottentially do something only if the specific turret does somehing
}

float PassiveComponent::getTarget() {
    Component::getTarget();
}

void PassiveComponent::onPlace() {
    //Do nothing, should be overrided by its children?
}
