#pragma once
#include "PickupableObject.h"
class CurrencyDrop :
    public PickupableObject
{
    public:
        CurrencyDrop(const Vector2& pos);
        int scrapAmt;
    protected:
        void onPickup();
    private:
        const int scrapConst = 1;
};

