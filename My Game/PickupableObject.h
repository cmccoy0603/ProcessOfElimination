#pragma once
#include "Object.h"
#include "UIManager.h"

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
        float pickupRadius = 20;
        float pullRadius;
        bool isPulled;
        float lifeTime;
        virtual void onPickup();
        bool isLeeway = true;
        float leeway = 25;
        //Something
};

