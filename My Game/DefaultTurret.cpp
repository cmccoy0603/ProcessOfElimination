/// \file HeadComponent.cpp

#include "DefaultTurret.h"
#include "ComponentIncludes.h"

DefaultTurret::DefaultTurret(const Vector2& pos) :
    AutoTurret(pos, .25f, 10, 200, projectileTypes::Basic)  ///< Constructor. Takes the cooldown and the damage and the projectiles speed and the projectiles type
{

} //constructor