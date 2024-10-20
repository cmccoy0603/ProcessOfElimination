/// \file Player.cpp
/// \brief Code for the game object class Player.

#include "Player.h"
#include "SnakeComponent.h"
#include "ComponentIncludes.h"

Player::Player(const Vector2& pos) :
    Segment(pos, eSprite::Snake_head) {  // Pass Snake_head as the sprite for the head

    tail = nullptr;

    m_pPlayer = this;
} //constructor

void Player::draw() {
    // Draw all body segments first
    for (auto i : segmentList) {    
        i->draw();  
    }

    // Draw the head last to ensure it appears on top
    Segment::draw();    // Draw this segment using the default draw() function from the segment class
}


void Player::move() {
    nextVec = *m_mousePos - m_vPos;
    m_fRoll = atan2(nextVec.y, nextVec.x);

    nextVec.Normalize();

    if(m_pKeyboard->Down(VK_LBUTTON) && (*m_mousePos - m_vPos).Length() > 10.0){
        m_vPos +=  nextVec * speed * m_pTimer->GetFrameTime();
    }

    if (prevSegment != nullptr) {
        prevVec = prevSegment->m_vPos - m_vPos;
    }

    for (auto i : segmentList) {
        i->move();
    }
} //move

/*
void Player::addSegment() {
    Segment* b = new Segment(m_vPos, eSprite::LogoSprite); // Pass LogoSprite for body segments
    b->player = this;

    if (tail != nullptr) {  //if the head is not the only segment:
        b->nextSegment = tail;  //this segment points to the current tail
        tail->prevSegment = b;  //the current tail points to this segment
        tail = b;   //this segment becomes the tail
    }
    else {  //if the head is the only segment:
        b->nextSegment = this;  //this segment points to the head
        prevSegment = b;    //the head points to this segment
        tail = b;   //this segment becomes the tail
    }

    segmentList.push_back(b);

}

*/


//changes
void Player::addSegment() {
    // If there is a tail, update it to be a body segment (LogoSprite)
    if (tail != nullptr) {
        tail->SetSprite(eSprite::LogoSprite);  // Make the current tail a body segment
    }

    // Determine the position for the new segment
    Vector2 newSegmentPos;
    if (tail != nullptr) {
        newSegmentPos = tail->m_vPos;  // Set to current tail's position
    }
    else {
        newSegmentPos = m_vPos;  // Only head exists, set to head's position
    }

    // Create the new segment as the new tail
    Segment* newTail = new Segment(newSegmentPos, eSprite::Snake_tail);  // The new segment becomes the tail

    newTail->player = this;

    if (tail != nullptr) {  // If there are existing segments:
        newTail->nextSegment = tail;          // Link the new tail to the current tail
        tail->prevSegment = newTail;          // Link the current tail back to the new tail
    }
    else {  // If the head is the only segment:
        newTail->nextSegment = this;          // Link the new tail to the head
        this->prevSegment = newTail;          // Link the head back to the new tail
    }

    tail = newTail;  // Update the tail pointer to the new tail
    segmentList.push_back(newTail);  // Add the new tail to the segment list

   
}



