#pragma once
#include "PickupableObject.h"

class FireRateUpgrade : public PickupableObject {
public:
    FireRateUpgrade(const Vector2& pos);
    void onPickup() override;
};
