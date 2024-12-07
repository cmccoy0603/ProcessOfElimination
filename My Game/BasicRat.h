#pragma once
#include "AbstractEnemy.h"
class BasicRat :
    public AbstractEnemy
{
public:
    BasicRat(const Vector2& position);
private:
    bool isBursting = true;
};

