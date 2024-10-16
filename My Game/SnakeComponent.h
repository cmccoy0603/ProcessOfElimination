/// \file component.h

#pragma once

#include "Object.h"
#include "Segment.h"

using namespace std;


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
    //virtual void addEffect(std::function<void(SnakeComponent*)> effect) { effect(this); }    ///< Add an effect to a component. Takes in a function that takes a snakeComponent* parameter and runs some code
    //virtual void removeEffect(std::function<void(SnakeComponent*)> effect) { effect(this); } ///< Does same thing as 
    void decreaseCooldown(float amt) { cooldown = max(0.0f, cooldown - amt); }
    void increaseCooldown(float amt) { cooldown += amt; }
    void addAngle(const vector<vector<float>>& angleList);   ///< Takes in a few different float arrays to denote the firing angles. 0-180 where 0 is the direction the the component is facing
    

protected:
    //Whatever variables all components will have (but want to keep private in the class)
    bool isAuto;    ///< Does the component trigger every time its cooldown is up?
    float cooldown; ///< Time (elapsed) until its ability triggers again. In Seconds presumably
    float totalTime;     ///< Keeps track of total time segment has been around.
    vector<vector<float>> validAngles;

}; //Component