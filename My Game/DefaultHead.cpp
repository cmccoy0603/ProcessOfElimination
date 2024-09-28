/// \file HeadComponent.cpp

#include "DefaultHead.h"
#include "ComponentIncludes.h"

DefaultHead::DefaultHead(const Vector2& pos) :
    HeadComponent(pos, .5f, 5, 5, projectileTypes::Basic) {
} //constructor

void DefaultHead::move() {
    HeadComponent::move();

} //move
