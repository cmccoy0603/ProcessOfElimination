/// \file Segment.h

#pragma once

#include "Object.h"


class Segment :
    public CCommon,
    public CObject
{
    friend class Player;

private:
    Segment* nextSegment;
    Segment* lastSegment;

public:
    Segment(const Vector2& pos); ///< Constructor.

    void move();

}; //Segment