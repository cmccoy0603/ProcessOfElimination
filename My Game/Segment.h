/// \file Segment.h

#pragma once

#include "Object.h"


class Segment :
    public CObject
{
    friend class Player;

private:
    Player* player; // pointer to the head. null when this segment is the head
    Segment* nextSegment; // pointer to the segment added before this one. null when this segment is the head
    Segment* prevSegment; // pointer to the segment added after this one. null when this segment is the tail

    Vector2 nextVec;    //vector towards the next segment
    Vector2 prevVec;    //vector towards the previous segment

    const float segmentDistance = 20.0; //the distance segments will maintain between eachother 

public:
    Segment(const Vector2& pos); ///< Constructor.
    virtual ~Segment();
    void move();

}; //Segment