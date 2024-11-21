#pragma once


#include "AbstractBoss.h"
#include "GameDefines.h"

class RatBoss : public AbstractBoss {
public:
    RatBoss(const Vector2& position);
   
protected:
private:
    int i = 0;
    bool isFiring = false;
    bool isCooldown = false;
    Vector2 firePos = Vector2(0, 0);
    Behavior* SniperBehavior;
    Behavior* radialBehavior;
    Behavior* shotGunBehavior;

};