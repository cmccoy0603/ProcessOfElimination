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
    std::function<void(SnakeComponent*)> comp = [](SnakeComponent* component) {
            component->decreaseCooldown(100.0f);
        };
    SnakeComponent* nextSeg = dynamic_cast<SnakeComponent*>(GetNextSegment());
    SnakeComponent* prevSeg = dynamic_cast<SnakeComponent*>(GetPrevSegment());
    if (nextSeg != nullptr) {
        nextSeg->addEffect(comp);
    }
    if (prevSeg != nullptr) {
        prevSeg->addEffect(comp);
    }
}

void FireRateComponent::onRemove() {
    std::function<void(SnakeComponent*)> comp = [](SnakeComponent* component) {
        component->increaseCooldown(1.0f);
        };
    SnakeComponent* nextSeg = dynamic_cast<SnakeComponent*>(GetNextSegment());
    SnakeComponent* prevSeg = dynamic_cast<SnakeComponent*>(GetPrevSegment());
    if (nextSeg != nullptr) {
        nextSeg->removeEffect(comp);
    }
    if (prevSeg != nullptr) {
        prevSeg->removeEffect(comp);
    }
}
