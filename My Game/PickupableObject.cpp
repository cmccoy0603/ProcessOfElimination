#include "PickupableObject.h"
#include "ObjectManager.h"
#include "ComponentIncludes.h"

PickupableObject::PickupableObject(eSprite sprite, const Vector2& pos, bool isPulled, float pullRadius, float lifeTime) :
    CObject(sprite, pos) {
    //Constructor
    this->isPulled = isPulled;
    this->pullRadius = pullRadius;
    this->lifeTime = lifeTime;
    startTime = m_pTimer->GetTime();
    endTime = startTime + lifeTime;
}

void PickupableObject::move() {
    //See if the object should die
    if (m_pTimer->GetTime() >= endTime) {
        kill();
        return;
    }


    //Get the distance from the player to the object
    float distance = m_vPos.Distance(m_vPos, m_pPlayer->m_vPos);

    //See if the object should be picked up. Then see if the object is in the pull radius and move it to the player
    if (distance < pickupRadius || (isLeeway && distance < pickupRadius + leeway)) {
        onPickup();
    }
    else if (isPulled && distance < pullRadius) {
        Vector2 direction = m_pPlayer->m_vPos - m_vPos;
        direction.Normalize();
        m_vPos += direction * pullSpeed * m_pTimer->GetFrameTime();
    }

}

void PickupableObject::onPickup() {
    kill();
}