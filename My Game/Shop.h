#pragma once

#include "Object.h"
#include "ObjectManager.h"
#include <vector>

class Shop :
    public CObject
{
public:
    Shop(const Vector2& pos);
    void move();

private:
    vector<eGameObjects> contents;
    vector<string> lines;
    bool open = false;

    static const int pickupCount = 3;
    static const int weaponCount = 2;

    const int weaponPrice = 14;
    const int pickupPrice = 4;

    int priceTable[pickupCount + weaponCount];

protected:
    void setContents(); //populates the content vector with the specified number of objects chosen randomly
};

#pragma once
