#pragma once
#include "AbstractEnemy.h"
class Bird :
    public AbstractEnemy
{
public:
    Bird(const Vector2& position);
private:
    bool isBursting = false;
    bool firstShot = true;
    float maxFloat;
    int i = 0;
    std::vector<Vector2> directions = {
        { 10, 0 }, { -10, 0 }, { 0, 10 }, { 0, -10 } };
};

