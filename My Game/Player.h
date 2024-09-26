/// \file Player.h
/// \brief Interface for the game object class CObject.

#pragma once

#include <list>

#include "Object.h"
#include "Segment.h"

using namespace std;

/// \brief The game object. 
///
/// Player is the abstract representation of an object.

class Player :
    public CCommon,
    public CObject
{
    friend class CObjectManager;

private:
    Vector2 moveDirection = Vector2::Zero;
    float speed = 500.0;

    list<Segment*> segmentList;

public:
    Player(const Vector2& pos); ///< Constructor.

    void move(); 
    void addSegment();
}; //Player