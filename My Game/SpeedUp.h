#pragma once
#include "PickupableObject.h"
class SpeedUp :
    public PickupableObject
{
public:
    SpeedUp(const Vector2& pos);

protected:
    void onPickup();
private:
    int SpeedInc = 10;
};