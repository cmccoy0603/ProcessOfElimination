/// \file FireRateComponent.cpp

#include "FireRateComponent.h"
#include "ComponentIncludes.h"

FireRateComponent::FireRateComponent(const Vector2& pos) :
    PassiveComponent(pos, false, 0) {
    //Whatever in constructor
    //onPlace();
} //constructor

void FireRateComponent::move() {
    PassiveComponent::move();

} //move

void FireRateComponent::shoot(float degrees) {
    PassiveComponent::shoot(degrees);
    //Pottentially do something only if the specific turret does somehing
}

float FireRateComponent::getTarget() {
    return PassiveComponent::getTarget();
}

void FireRateComponent::onPlace() {
    SnakeComponent* nextSeg = dynamic_cast<SnakeComponent*>(GetNextSegment());
    SnakeComponent* prevSeg = dynamic_cast<SnakeComponent*>(GetPrevSegment());
    if (nextSeg != nullptr) {
        effectedSegments.push_back(nextSeg);
    }
    if (prevSeg != nullptr) {
        effectedSegments.push_back(nextSeg);
    }

    for (auto i = effectedSegments.begin(); i != effectedSegments.end(); i++) {
        (*i)->decreaseCooldown(.5f);
    }
}

void FireRateComponent::onRemove() {
    for (auto i = effectedSegments.begin(); i != effectedSegments.end(); i++) {
        (*i)->increaseCooldown(.5f);
    }
}
