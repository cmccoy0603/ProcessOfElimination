#pragma once

#include "AbstractEnemy.h"
#include "GameDefines.h"

class MachineGunner : public AbstractEnemy {
public:
    MachineGunner(const Vector2& position);

protected:
    int i = 0;
    bool isFiring = false;
    Vector2 firePos;
    float fireDeg;
};