#include "BigBattery.h"
#include "PickupableObject.h"
#include "ObjectManager.h"
#include "ComponentIncludes.h"

BigBattery::BigBattery(const Vector2& pos) :
    PickupableObject(eSprite::Ball, pos, true, 100, 10) {
    pickupRadius = m_pPlayer->GetShape()->GetRadius();
    m_f4Tint = XMFLOAT4(Colors::Blue); //Make it green
	isPulled = false;
}

void BigBattery::onPickup() {
    m_pPlayer->IncEnergycap();
        PickupableObject::onPickup();
    }
    //Play a fun noise


   // PickupableObject::onPickup();
