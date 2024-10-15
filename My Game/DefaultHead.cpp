/// \file DefaultHead.cpp

#include "DefaultHead.h"
#include "ComponentIncludes.h"

DefaultHead::DefaultHead(const Vector2& pos) :
    HeadComponent(pos, .5f, 5, 1000, projectileTypes::Basic) {
} //constructor