/// \file Segment.cpp
/// \brief Code for the game object class Segment.

#include "SnakeComponent.h"
#include "ComponentIncludes.h"

SnakeComponent::SnakeComponent(const Vector2& pos, bool isAuto, float cooldown) :
    Segment(pos, eSprite::Snake_head) {  // Pass the appropriate sprite type here
    //Whatever in constructor
    this->isAuto = isAuto;
    this->cooldown = cooldown;
    totalTime = 0;
} //constructor

void SnakeComponent::move() {
    trigger();
    Segment::move();

} //move

//Determine if the component should "shoot"
void SnakeComponent::trigger() {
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

void SnakeComponent::shoot(float degrees) {
    //Leave empty. Will be defined by any subclasseses
    printf("Shoot in the component class. This shouldn't be called");
}

float SnakeComponent::getTarget() {
    //Just return something. Will be properly defined by subclasses
    return 0;
}