#pragma once
//file HeadComponent.h

#include "Object.h"
#include "Projectile.h"
#include "TurretComponent.h"



class HeadComponent :
    public TurretComponent
{

private:
    //Something

public:
    HeadComponent(const Vector2& pos, float, float, float, projectileTypes); ///< Constructor. Takes the cooldown and the damage and the projectiles speed and the projectiles type
    void trigger();                   ///< The components effect (like shooting or buff or something). Takes in float thats the elapsed time
    virtual void shoot(float);        ///< The function that determines what the component does upon triggering
    virtual float getTarget();
    void move();
    void draw();

protected:

}; //Turret Component