#include "BatteryDrop.h"

#include "PickupableObject.h"
#include "ObjectManager.h"
#include "ComponentIncludes.h"

BatteryDrop::BatteryDrop(const Vector2& pos) :
    PickupableObject(eSprite::Ball, pos, true, 100, 100) {
    isPulled = false;
    pickupRadius = m_pPlayer->GetShape()->GetRadius();
    m_f4Tint = XMFLOAT4(Colors::Green); //Make it gold
}

void BatteryDrop::onPickup() {
    if (m_pPlayer->getrecharge() < 3) {
        m_pPlayer->incrementrecharge();
        PickupableObject::onPickup();
    }
    //Play a fun noise


   // PickupableObject::onPickup();
}