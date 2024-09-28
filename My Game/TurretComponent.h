#pragma once
//file TurretComponent.h

#include "Object.h"
#include "SnakeComponent.h"


class TurretComponent :
    public SnakeComponent
{

private:
    //Something

public:
    TurretComponent(const Vector2& pos, float, float, float, projectileTypes); ///< Constructor. Takes if the component is auto and the cooldown and the damage and the projectiles speed and the projectiles type
    void trigger(); ///< The components effect (like shooting or buff or something). Takes in float thats the elapsed time
    virtual void shoot(float);        ///< The function that determines what the component does upon triggering
    virtual float getTarget();
    void move();

protected:
    float damage;       ///< However much damage the projectile will do
    float projSpeed;    ///< The speed of the projectile
    projectileTypes projectile;

}; //Turret Component