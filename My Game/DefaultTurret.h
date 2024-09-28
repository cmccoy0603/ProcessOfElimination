#pragma once
//file AutoTurret.h

#include "Object.h"
#include "AutoTurret.h"


class DefaultTurret :
    public AutoTurret
{

private:
    //Something

public:
    DefaultTurret(const Vector2& pos); ///< Constructor. Takes the cooldown and the damage and the projectiles speed and the projectiles type
    void move();

protected:

}; //Turret Component