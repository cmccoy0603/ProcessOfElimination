/// \file component.h

#pragma once

#include "Object.h"
#include "Segment.h"


class SnakeComponent :
    public Segment
{

private:
    //Something

public:
    SnakeComponent(const Vector2& pos, bool, float); ///< Constructor. Takes if the component is auto and the cooldown
    void trigger();      ///< The components effect (like shooting or buff or something). Takes in float thats the elapsed time
    virtual void shoot(float);        ///< The function that determines what the component does upon triggering. Takes in a direction in degrees (pointing from segment to target)
    void move();
    virtual float getTarget();        ///< This function returns the direction (in degrees) to the target its aiming at

protected:
    //Whatever variables all components will have (but want to keep private in the class)
    bool isAuto;    ///< Does the component trigger every time its cooldown is up?
    float cooldown; ///< Time (elapsed) until its ability triggers again. In Seconds presumably
    float totalTime;     ///< Keeps track of total time segment has been around.

}; //Component