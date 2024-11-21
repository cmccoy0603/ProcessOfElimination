#pragma once
#include "PickupableObject.h"

class HealthPot : public PickupableObject {
public:
    HealthPot(const Vector2& pos);

protected:
    void onPickup() override;

private:
    float healAmount = 20.0f; // Amount to heal
};