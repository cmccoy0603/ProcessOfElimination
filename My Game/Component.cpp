/// \file Segment.cpp
/// \brief Code for the game object class Segment.

#include "Component.h"
#include "ComponentIncludes.h"

Component::Component(const Vector2& pos, bool isAuto, float cooldown) :
    Segment(pos) {
    //Whatever in constructor
    this->isAuto = isAuto;
    this->cooldown = cooldown;
    totalTime = 0;
} //constructor

void Component::move() {
    Segment::move();

} //move

//Determine if the component should "shoot"
void Component::trigger(float elapsed) {
    if (isAuto) {
        return;
    }
    totalTime += elapsed;
    //Just do some casting and hope it doesn't kill the preformance (this will)
    if ((int)totalTime % (int)cooldown == 0) {
        shoot(getTarget());
    }
}

void Component::shoot(float degrees) {
    //Leave empty. Will be defined by any subclasseses
    printf("Shoot in the component class. This shouldn't be called");
}

float Component::getTarget() {
    //Just return something. Will be properly defined by subclasses
    return 0;
}