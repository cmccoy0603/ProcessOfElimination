#pragma once
//file AutoTurret.h

#include "Object.h"
#include "AutoTurret.h"


class ShotgunTurret :
    public AutoTurret
{

private:
    //Something
    float spread = 30;
    int numShots = 3;
public:
    ShotgunTurret(const Vector2& pos); ///< Constructor. Takes the cooldown and the damage and the projectiles speed and the projectiles type
    void shoot(float);        ///< The function that determines what the component does upon triggering
protected:

}; //Turret Component