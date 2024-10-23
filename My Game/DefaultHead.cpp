/// \file DefaultHead.cpp

#include "DefaultHead.h"
#include "ComponentIncludes.h"

DefaultHead::DefaultHead(const Vector2& pos) :
    HeadComponent(pos, .5, 2, 450, projectileTypes::Basic) {
} //constructor

