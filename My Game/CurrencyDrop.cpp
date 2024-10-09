#include "CurrencyDrop.h"

#include "PickupableObject.h"
#include "ObjectManager.h"
#include "ComponentIncludes.h"

CurrencyDrop::CurrencyDrop(const Vector2& pos) :
    PickupableObject(eSprite::Ball, pos, true, 100, 10) {
    
}

void CurrencyDrop::onPickup() {
    //TODO: Actually increase the amount of money the player has
    //TODO: Whenever the shop manager is set up increase the money there
    m_scrapAmt += (*m_scrapAmt) + scrapAmt;
    //Play a fun noise

    PickupableObject::onPickup();
}