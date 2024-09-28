/// \file Segment.cpp
/// \brief Code for the game object class Segment.

#include "Segment.h"
#include "ComponentIncludes.h"

Segment::~Segment() {
}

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


    nextVec.Normalize();    //nextVec needs to be normalized for the next step, dont use it again after this if you need its magnatude
    m_vPos = nextSegment->m_vPos + -nextVec * segmentDistance;  //snap the segment into position behind the one ahead of it

} //move


