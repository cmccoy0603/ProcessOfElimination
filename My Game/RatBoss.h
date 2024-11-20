#pragma once


#include "AbstractEnemy.h"
#include "GameDefines.h"

class RatBoss : public AbstractEnemy {
public:
    RatBoss(const Vector2& position);
   
protected:
private:
   
    Behavior* SniperBehavior;
    Behavior* radialBehavior;
    Behavior* shotGunBehavior;

};