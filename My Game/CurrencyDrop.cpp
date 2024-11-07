#include "CurrencyDrop.h"

#include "PickupableObject.h"
#include "ObjectManager.h"
#include "ComponentIncludes.h"

CurrencyDrop::CurrencyDrop(const Vector2& pos) :
    PickupableObject(eSprite::Ball, pos, true, 100, 10) {
    pickupRadius = m_pPlayer->GetShape()->GetRadius();
    m_f4Tint = XMFLOAT4(Colors::Gold); //Make it gold
    scrapAmt = scrapConst;
}

void CurrencyDrop::onPickup() {
    
    //TODO: Whenever the shop manager is set up increase the money there
    if (m_scrapAmt != nullptr) {
        *m_scrapAmt += scrapAmt;
    }
    else {
        m_scrapAmt = new int;
        *m_scrapAmt = scrapAmt;
    }
    
    //Play a fun noise


    PickupableObject::onPickup();
}