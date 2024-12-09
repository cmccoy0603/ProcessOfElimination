#pragma once

#include "Object.h"
#include "ObjectManager.h"

class Shop :
    public CObject
{
public:
    Shop(const Vector2& pos);
    void move();

private:
    vector<eGameObjects> contents;

protected:
    void setContents(int count); //populates the content vector with the specified number of objects chosen randomly
};

#pragma once
