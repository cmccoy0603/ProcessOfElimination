#pragma once

#include "Object.h"
#include "ObjectManager.h"

class Chest :
    public CObject
{
public:
    Chest(const Vector2& pos);
    void move();
    void open();

private:
    vector<eGameObjects> contents;
    float openRadius = 200.0;   //radius player must be in to drain energy
    float openCost = 20.0;  //amount of energy needed to open
    float drainRate = 5.0;  //energy drained per second
    float storedEnergy = 0.0;   //energy contributed to opening so far
protected:
    void setContents(int count); //populates the content vector with the specified number of objects chosen randomly
};

