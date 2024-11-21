#pragma once

#include "PickupableObject.h"

class DamageUpgrade : public PickupableObject {
public:
    DamageUpgrade(const Vector2& pos);
    void onPickup() override;
};
