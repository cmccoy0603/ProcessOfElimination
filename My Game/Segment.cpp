/// \file Segment.cpp
/// \brief Code for the game object class Segment.

#include "Segment.h"
#include "ComponentIncludes.h"

Segment::~Segment() {
}

Segment::Segment(const Vector2& pos, eSprite spriteType) :
    //CObject(isHead ? eSprite::Snake_head : eSprite::LogoSprite, pos) {  // Select Snake_head for the head, Snake_body for the rest
    CObject(spriteType, pos) {  // Use the spriteType passed in  to pick what the sprite to get (head, body or tail)
    player = nullptr;
    nextSegment = nullptr;
    prevSegment = nullptr;
    m_fXScale = 0.25;
    m_fYScale = 0.25;
    angle = 0.0;
} //constructor


void Segment::SetSprite(eSprite newSprite) {
    m_eSprite = newSprite;  // Update the segment's sprite
}

void Segment::move() {
    nextVec = nextSegment->m_vPos - m_vPos; //difference between next segments position and this segments position

    if (prevSegment != nullptr) {
        prevVec = prevSegment->m_vPos - m_vPos;
    }
    else {  //if there is no segment behind this one, prevVec points directly away from nextVec instead
        prevVec = -nextVec;
    }

    angle = GetRadiansBetween(nextSegment->nextVec, nextVec);

    if (abs(angle) > maxBend) {
        float correction = abs(angle) - maxBend;    //rotates the next segments prevVec back within the bounds to find where this one should go
        if (angle < 0) correction *= -1;
        m_vPos += bendElasticity * RotateVector(nextSegment->prevVec, correction);
    }
    
    Vector2 direction = m_vPos - nextSegment->m_vPos;
    direction.Normalize();
    m_fRoll = atan2(nextVec.y, nextVec.x);
    m_vPos = nextSegment->m_vPos + direction * segmentDistance;  //snap the segment into position behind the one ahead of it
} //move


