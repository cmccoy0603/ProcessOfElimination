#pragma once
#include "PickupableObject.h"
class HealthUp :
    public PickupableObject
{
public:
    HealthUp(const Vector2& pos);

protected:
    void onPickup();
private:
    int HealthInc = 15;
};