/// \file Player.cpp
/// \brief Code for the game object class Player.

#include "Player.h"
#include "SnakeComponent.h"
#include "ComponentIncludes.h"

Player::Player(const Vector2& pos) :
    Segment(pos) {

    tail = nullptr;
    m_pPlayer = this;
    CalculateBoundingBox(); // Initialize bounding box
} //constructor

void Player::draw() {
    Segment::draw();    //draw this segment using the default draw() function from the segment class

    for (auto i : segmentList) {    //then also draw every other segment
        i->draw();
    }
}

void Player::move() {
    nextVec = *m_mousePos - m_vPos;
    m_fRoll = atan2(nextVec.y, nextVec.x);

    nextVec.Normalize();

    if (m_pKeyboard->Down(VK_LBUTTON) && (*m_mousePos - m_vPos).Length() > 10.0) {
        m_vPos += nextVec * speed * m_pTimer->GetFrameTime();
    }

    if (prevSegment != nullptr) {
        prevVec = prevSegment->m_vPos - m_vPos;
    }

    for (auto i : segmentList) {
        i->move();
    }
    CalculateBoundingBox(); // Update bounding box after moving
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
}

void Player::CalculateBoundingBox() {
    // Initialize min and max points
    Vector2 minPoint = m_vPos;
    Vector2 maxPoint = m_vPos;

    // Update min and max points based on segments
    for (auto i : segmentList) {
        if (i->m_vPos.x < minPoint.x) minPoint.x = i->m_vPos.x;
        if (i->m_vPos.y < minPoint.y) minPoint.y = i->m_vPos.y;
        if (i->m_vPos.x > maxPoint.x) maxPoint.x = i->m_vPos.x;
        if (i->m_vPos.y > maxPoint.y) maxPoint.y = i->m_vPos.y;
    }

    // Calculate center and extents
    Vector2 center = (minPoint + maxPoint) * 0.5f;
    Vector2 extents = (maxPoint - minPoint) * 0.5f;

    // Update bounding box
    m_boundingBox.Center = XMFLOAT3(center.x, center.y, 0.0f);
    m_boundingBox.Extents = XMFLOAT3(extents.x, extents.y, 0.0f);
}

Vector2 Player::getHitboxSize() const {
    return Vector2(m_boundingBox.Extents.x * 2, m_boundingBox.Extents.y * 2);
}