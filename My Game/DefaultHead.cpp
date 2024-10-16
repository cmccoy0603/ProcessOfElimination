/// \file DefaultHead.cpp

#include "DefaultHead.h"
#include "ComponentIncludes.h"

DefaultHead::DefaultHead(const Vector2& pos) :
    HeadComponent(pos, 1.5, 5, 300, projectileTypes::Basic) {
} //constructor