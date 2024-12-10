#pragma once
#include "PickupableObject.h"

class EnergyPot : public PickupableObject {
public:
    EnergyPot(const Vector2& pos);

protected:
    void onPickup() override;

private:
    float refillAmount = 20.0f; // Amount to heal
}; 
