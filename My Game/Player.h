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
    public Segment
{
    friend class CObjectManager;

private:
    Vector2 moveDirection = Vector2::Zero;  //the direction you will move in this frame
    float speed = 500.0;    //movement speed

    list<Segment*> segmentList; //list of all segments except the head

    Segment* tail; // the current last segment

public:
    Player(const Vector2& pos); ///< Constructor.

    void draw();
    void move(); 
    void addSegment();
    void addSegment(Segment*);
}; //Player