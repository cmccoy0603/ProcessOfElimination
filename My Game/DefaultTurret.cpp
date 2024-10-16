/// \file HeadComponent.cpp

#include "DefaultTurret.h"
#include "ComponentIncludes.h"

DefaultTurret::DefaultTurret(const Vector2& pos) :
    AutoTurret(pos, 2.0f, 10, 200, projectileTypes::Basic) {
    //The angle that the tower can fire at
    addAngle({
        {0,70},
        {160,180}
        });
} //constructor