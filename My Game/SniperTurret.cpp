/// \file HeadComponent.cpp

#include "SniperTurret.h"
#include "ComponentIncludes.h"

SniperTurret::SniperTurret(const Vector2& pos) :
    AutoTurret(pos, 6.0f, 25, 500, projectileTypes::Basic) {
    //The angle that the tower can fire at
    addAngle({
        {0,180}
        });
} //constructor