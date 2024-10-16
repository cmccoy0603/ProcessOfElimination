#pragma once
//file PassiveComponent.h

#include "Object.h"
#include "SnakeComponent.h"
#include <list>

using namespace std;

class PassiveComponent :
    public SnakeComponent
{

private:
    //Something

public:
    PassiveComponent(const Vector2& pos, bool, float); ///< Constructor. Takes if the component is auto and the cooldown
    void trigger(); ///< The components effect (like shooting or buff or something). Takes in float thats the elapsed time
    virtual void shoot(float);        ///< The function that determines what the component does upon triggering
    virtual float getTarget();
    virtual void onPlace();           ///< The function to be overriden for each component. 
    virtual void onRemove();          ///< What to do when the component is removed (the effect goes away)
    void move();

protected:
    list<SnakeComponent*> effectedSegments;
}; //Turret Component