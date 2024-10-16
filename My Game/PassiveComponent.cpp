/// \file PassiveComponent.cpp

#include "PassiveComponent.h"
#include "ComponentIncludes.h"

PassiveComponent::PassiveComponent(const Vector2& pos, bool isAuto, float cooldown) :
    SnakeComponent(pos, isAuto, cooldown) {
    //Whatever in constructor
    onPlace();
} //constructor

void PassiveComponent::move() {
    SnakeComponent::move();

} //move

//Determine if the component should "shoot"
void PassiveComponent::trigger() {
    SnakeComponent::trigger();
}

void PassiveComponent::shoot(float degrees) {
    SnakeComponent::shoot(degrees);
    //Pottentially do something only if the specific turret does somehing
}

float PassiveComponent::getTarget() {
    return SnakeComponent::getTarget();
}

void PassiveComponent::onPlace() {
    //Do nothing, should be overrided by its children?
}

void PassiveComponent::onRemove() {
    //Do nothing, should be overrided by its children?
}
