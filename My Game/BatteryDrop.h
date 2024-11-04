#pragma once
#pragma once
#include "PickupableObject.h"
class BatteryDrop :
    public PickupableObject
{
public:
    BatteryDrop(const Vector2& pos);
    int Battery = batteryconst;
protected:
    void onPickup();
private:
    const int batteryconst = 1;
};

