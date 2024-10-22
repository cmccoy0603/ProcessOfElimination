/// \file Player.cpp
/// \brief Code for the game object class Player.

#include "Player.h"
#include "SnakeComponent.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"

Player::Player(const Vector2& pos) :
    Segment(pos, eSprite::Snake_head) {  // Pass Snake_head as the sprite for the head

    tail = nullptr;

    m_pPlayer = this;
    /*
    for (int i = 0; i < 20; i++) {  //add a few segments when its created so you dont have to spam space every time you test something
        addSegment();
    }
    */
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
	CObject::move();
    if (lastMousePos != *m_mousePos) {  //enable mouse movement if the mouse is in a new position
        mouseMoving = true;
        lastMousePos = *m_mousePos;
    }
    if (m_pKeyboard->Down('A') || m_pKeyboard->Down('D')) {   //disable mouse movement if keyboard movement inputs are held
        mouseMoving = false;
    }

    float angleDiff = GetRadiansBetween(nextVec, *m_mousePos - m_vPos); //angle between current direction and desired direction
    if (mouseMoving && abs(angleDiff) > 0.1) {
        if (signbit(angleDiff)) {
            nextVec = RotateVector(nextVec, rotationSpeed * m_pTimer->GetFrameTime()); //rotate counterclockwise
        }
        else {
            nextVec = RotateVector(nextVec, -rotationSpeed * m_pTimer->GetFrameTime());    //rotate clockwise
        }
    }
    else {
        if (m_pKeyboard->Down('A')) {
            nextVec = RotateVector(nextVec, rotationSpeed * m_pTimer->GetFrameTime()); //rotate counterclockwise
        }
        if (m_pKeyboard->Down('D')) {
            nextVec = RotateVector(nextVec, -rotationSpeed * m_pTimer->GetFrameTime());    //rotate clockwise
        }
    }

    m_fRoll = atan2(nextVec.y, nextVec.x);  //set the sprites rotation to match

    nextVec.Normalize();

    bool moving = m_pKeyboard->Down(VK_LBUTTON) || m_pKeyboard->Down('W');  //moving forward
    bool notNearMouse = !mouseMoving || (*m_mousePos - m_vPos).Length() > 10.0; //stop moving when you reach the mouse, for mouse movement only

    if(moving && notNearMouse){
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
    m_pObjectManager->addCollisionObject(b);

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
    m_pObjectManager->addCollisionObject(newTail);
   
}

void Player::addSegment(Segment* newTail) {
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
    newTail->m_vPos = newSegmentPos;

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
    m_pObjectManager->addCollisionObject(newTail);

}

void Player::CollisionResponse(const BoundingBox& b, const Vector2& v, CObject* obj) {
    CObject::CollisionResponse(b, v, obj);
}

Segment* Player::getNearestSegment(Vector2 pos) {
    Segment* closestSegment = this;
    float closestDist = (m_vPos - pos).Length();

    for (auto i : segmentList) {
        float dist = (i->m_vPos - pos).Length();
        if (dist < closestDist) {
            closestDist = dist;
            closestSegment = i;
        }
    }

    return closestSegment;
}

bool Player::replaceSegment(Segment* newSeg) {
    bool replaced = false;
    //Loop through all of the segments
    for (auto i = segmentList.begin(); i != segmentList.end(); i++) {
        //Find one that can be updated
        if ((*i)->getIsEmpty() && !replaced) {
            //Set up the new segments pointers
            Segment* old = (*i);
            Segment* prev = old->GetPrevSegment();
            newSeg->nextSegment = old->nextSegment;
            newSeg->prevSegment = old->prevSegment;
            newSeg->player = old->player;

            newSeg->m_vPos = old->m_vPos;   //set the new segments position and rotation so it doesnt pop in
            newSeg->nextVec = old->nextVec;

            if (prev != nullptr) {
                prev->nextSegment = newSeg;
            }
            else {
                //This segment must be the tail, so set it as the tail.
                tail = newSeg;
            }
            newSeg->nextSegment->prevSegment = newSeg;

            //Replace the old segment with the new one
            *i = newSeg;
            //Add the new segment to the object manager
            m_pObjectManager->addCollisionObject(newSeg);
            //Delete the old segment to free up space
            old->kill();
            replaced = true;

        }
    }
    if (!replaced) {
        delete newSeg;
    }
    return replaced;
}

void Player::takeDamage(int damage) {
    currentHealth -= damage;

    printf("segment disabled, took %d damage\n", damage);

    if (currentHealth <= 0) {
        death();
    }
}

void Player::death() {
    printf("you died :(\n");  //make this do something later
}
