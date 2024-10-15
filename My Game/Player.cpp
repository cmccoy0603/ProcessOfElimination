/// \file Player.cpp
/// \brief Code for the game object class Player.

#include "Player.h"
#include "SnakeComponent.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"

Player::Player(const Vector2& pos) :
    Segment(pos){

    tail = nullptr;

    m_pPlayer = this;
} //constructor

void Player::draw() {
    Segment::draw();    //draw this segment using the default draw() function from the segment class

    for (auto i : segmentList) {    //then also draw every other segment
        i->draw();  
    }
}

void Player::move() {
	CObject::move();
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

void Player::addSegment() {
    Segment* b = new Segment(m_vPos);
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
    m_pObjectManager->addCollisionObject(b);

}

void Player::addSegment(Segment* b) {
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
    m_pObjectManager->addCollisionObject(b);
}

void Player::CollisionResponse(const BoundingBox& b, const Vector2& v, CObject* obj) {
    CObject::CollisionResponse(b, v, obj);
}
