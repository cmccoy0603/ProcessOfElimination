#pragma once

#include "PickupableObject.h"
class BigBattery :
    public PickupableObject
{
public:
    BigBattery(const Vector2& pos);
    
protected:
    void onPickup();
private:
     int Energyinc = 10;
};

