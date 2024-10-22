#pragma once
#pragma once
//file AutoTurret.h

#include "Object.h"
#include "AutoTurret.h"


class SniperTurret :
    public AutoTurret
{

private:
    //Something

public:
  SniperTurret(const Vector2& pos); ///< Constructor. Takes the cooldown and the damage and the projectiles speed and the projectiles type

protected:

}; //Turret Component