#pragma once
//file FireRateComponent.h

#include "Object.h"
#include "PassiveComponent.h"
#include <list>

using namespace std;

class FireRateComponent :
    public PassiveComponent
{

private:
    //Something

public:
    FireRateComponent(const Vector2& pos); ///< Constructor. Takes if the component
    void shoot(float);        ///< The function that determines what the component does upon triggering
    float getTarget();
    void onPlace() override;           ///< The function to be overriden for each component. 
    void onRemove();          ///< What to do when the component is removed (the effect goes away)
    void move();

protected:

}; //Turret Component