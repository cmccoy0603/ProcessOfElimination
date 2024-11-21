#include "HealthUp.h"
#include "PickupableObject.h"
#include "ObjectManager.h"
#include "ComponentIncludes.h"

HealthUp::HealthUp(const Vector2& pos) :
    PickupableObject(eSprite::Ball, pos, true, 100, 10) {
    m_f4Tint = XMFLOAT4(Colors::Red); //Make it green
    isPulled = false;
}

void HealthUp::onPickup() {
    m_pPlayer->upgradeHealthCap(15.0f);
    PickupableObject::onPickup();

}
//Play a fun noise



