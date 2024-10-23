#pragma once

#include "AbstractEnemy.h"
#include "GameDefines.h"

class MachineGun : public AbstractEnemy {
public:
    MachineGun(const Vector2& position);

protected:
    int i = 0;
    bool isFiring = false;
    bool isCooldown = false;
    Vector2 firePos = Vector2(0,0);
};