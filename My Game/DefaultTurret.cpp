/// \file HeadComponent.cpp

#include "DefaultTurret.h"
#include "ComponentIncludes.h"

DefaultTurret::DefaultTurret(const Vector2& pos) :
    AutoTurret(pos, 1, 10, 2.5f, projectileTypes::Basic) {
} //constructor

void DefaultTurret::move() {
    AutoTurret::move();

} //move