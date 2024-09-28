#pragma once
//file PassiveComponent.h

#include "Object.h"
#include "SnakeComponent.h"


class PassiveComponent :
    public SnakeComponent
{

private:
    //Something

public:
    PassiveComponent(const Vector2& pos, float); ///< Constructor. Takes if the component is auto and the cooldown
    void trigger(); ///< The components effect (like shooting or buff or something). Takes in float thats the elapsed time
    virtual void shoot(float);        ///< The function that determines what the component does upon triggering
    virtual float getTarget();
    virtual void onPlace();
    void move();

protected:

}; //Turret Component