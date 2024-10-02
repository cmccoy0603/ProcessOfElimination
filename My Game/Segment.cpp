/// \file Segment.cpp
/// \brief Code for the game object class Segment.

#include "Segment.h"
#include "ComponentIncludes.h"

Segment::Segment(const Vector2& pos) :
    CObject(eSprite::LogoSprite, pos) {
    player = nullptr;
    nextSegment = nullptr;
    prevSegment = nullptr;
    m_fXScale = 0.25;
    m_fYScale = 0.25;
} //constructor

void Segment::move() {
    nextVec = nextSegment->m_vPos - m_vPos; //difference between next segments position and this segments position

    if (prevSegment != nullptr) {
        prevVec = prevSegment->m_vPos - m_vPos;
    }
    else {  //if there is no segment behind this one, prevVec points directly away from nextVec instead
        prevVec = -nextVec;
    }

<<<<<<< Updated upstream

    nextVec.Normalize();    //nextVec needs to be normalized for the next step, dont use it again after this if you need its magnatude
    m_vPos = nextSegment->m_vPos + -nextVec * segmentDistance;
=======
    angle = GetDegrees(nextVec, nextSegment->nextVec);
    
    if (abs(angle) > maxBend) {
        float correction = maxBend - abs(angle);    //rotates the next segments prevVec back within the bounds to find where this one should go
        if (angle < 0) correction *= -1;
        m_vPos.x = bendElasticity * (cos(nextSegment->prevVec.x * correction) - sin(nextSegment->prevVec.y * correction));
        m_vPos.y = bendElasticity * (sin(nextSegment->prevVec.x * correction) + cos(nextSegment->prevVec.y * correction));
    }
    
    Vector2 direction = m_vPos - nextSegment->m_vPos;
    direction.Normalize();
    m_fRoll = GetDegrees(Vector2::UnitY, direction);
    m_vPos = nextSegment->m_vPos + direction * segmentDistance;  //snap the segment into position behind the one ahead of it
>>>>>>> Stashed changes

} //move


