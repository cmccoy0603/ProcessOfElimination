/// \file DefaultHead.cpp

#include "DefaultHead.h"
#include "ComponentIncludes.h"

DefaultHead::DefaultHead(const Vector2& pos) :
    HeadComponent(pos, .75, 5, 450, projectileTypes::Basic) {
} //constructor