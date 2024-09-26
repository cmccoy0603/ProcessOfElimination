/// \file Segment.cpp
/// \brief Code for the game object class Segment.

#include "Segment.h"
#include "ComponentIncludes.h"

Segment::Segment(const Vector2& pos) :
    CObject(eSprite::LogoSprite, pos) {
    m_fXScale = 0.5;
    m_fYScale = 0.5;
} //constructor

void Segment::move() {
    
} //move


