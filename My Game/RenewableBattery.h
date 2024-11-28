#pragma once

#include "PickupableObject.h"
class RenewableBattery :
    public PickupableObject
{
public:
    RenewableBattery(const Vector2& pos);

protected:
    void onPickup();
};

