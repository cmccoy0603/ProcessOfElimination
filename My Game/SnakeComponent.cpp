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

    isEmpty = false;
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
    if (disabled) {
        return;
    }
    totalTime += m_pTimer->GetFrameTime();

    //See if the cooldown and totaltime are within an acceptable range
    if ((cooldown - totalTime) < .005) {
        totalTime = 0;
        float degree = getTarget();
        //See if the degree should be shot
        if (degree != NULL) {
            shoot(degree);
        }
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

//Get the angles from [0-180] and extend that to 360.
void SnakeComponent::addAngle(const vector<vector<float>>& angleList) {
    for (vector<float> angleRange : angleList) {
        //Translate the angle to 360 aswell
        float lowRange = 360 - angleRange.at(1);
        float highRange = 360 - angleRange.at(0);
        vector<float> newAngle;
        newAngle.push_back(lowRange);
        newAngle.push_back(highRange);
        validAngles.push_back(angleRange);
        validAngles.push_back(newAngle);
    }
}