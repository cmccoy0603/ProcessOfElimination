#pragma once
#include "PickupableObject.h"

class HealthPot : public PickupableObject {
public:
    HealthPot(const Vector2& pos);

    void SetHealAmount(float amount) { healAmount = amount; }

protected:
    void onPickup() override;

private:
    float healAmount = 30.0f; // Amount to heal
};