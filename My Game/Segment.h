/// \file Segment.h

#pragma once

#include "LivingE.h"


class Segment :
    public LivingEntity
{
    friend class Player;

protected:
    Player* player; // pointer to the head. null when this segment is the head
    Segment* nextSegment; // pointer to the segment added before this one. null when this segment is the head
    Segment* prevSegment; // pointer to the segment added after this one. null when this segment is the tail

    Vector2 nextVec;    //vector towards the next segment
    Vector2 prevVec;    //vector towards the previous segment
    float angle;    //angle between nextVec and the next segments nextVec
    
    const float segmentDistance = 50.0; //the distance segments will maintain between eachother 
    const float maxBend = PI/6.0; //the max angle a segment can have between the next segment
    const float bendElasticity = 0.2;   //how quickly a segment will return within the max bend limit (1.0 is instant)

<<<<<<< Updated upstream
=======
    float regenRate = 1.0;
    bool disabled = false;

protected:

    Segment* GetNextSegment() { 
        return nextSegment; 
    }
    Segment* GetPrevSegment() { return prevSegment; }
    Vector2 GetNextVec() { return nextVec; }
>>>>>>> Stashed changes
public:
    Segment(const Vector2& pos); ///< Constructor.
    virtual ~Segment();
    void move();
<<<<<<< Updated upstream
=======
    void CollisionResponse(const BoundingBox&, const Vector2&, CObject*);
    bool getIsEmpty() { return isEmpty; }
    void onDeath();
    void regen();
>>>>>>> Stashed changes

}; //Segment