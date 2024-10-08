/// \file HeadComponent.cpp

#include "DefaultTurret.h"
#include "ComponentIncludes.h"

DefaultTurret::DefaultTurret(const Vector2& pos) :
    AutoTurret(pos, .25f, 10, 1000, projectileTypes::Basic) {
} //constructor