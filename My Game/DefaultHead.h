#pragma once
//file DefaultHead.h

#include "Object.h"
#include "HeadComponent.h"

class DefaultHead :
    public HeadComponent
{

private:
    //Something

public:
    DefaultHead(const Vector2& pos); ///< Constructor. Takes the cooldown and the damage and the projectiles speed and the projectiles type
    void shoot(float);        ///< The function that determines what the component does upon triggering
    float getTarget();
    void move();

protected:

}; //Turret Component