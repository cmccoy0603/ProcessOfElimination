#pragma once
#include "Object.h"

class PickupableObject :
    public CObject
{
    public:
        PickupableObject(eSprite sprite, const Vector2& pos, bool isPulled, float pullRadius, float lifeTime);
        void move();
        //Somethng
    private:
        float startTime;
        float endTime;
        //Something
    protected:
        float pullSpeed = 50;
        const float pickupRadius = 5;
        float pullRadius;
        bool isPulled;
        float lifeTime;
        virtual void onPickup();
        //Something
};

