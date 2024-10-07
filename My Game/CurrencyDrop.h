#pragma once
#include "PickupableObject.h"
class CurrencyDrop :
    public PickupableObject
{
    public:
        CurrencyDrop(eSprite sprite, const Vector2& pos);
    protected:
        void onPickup();
};

