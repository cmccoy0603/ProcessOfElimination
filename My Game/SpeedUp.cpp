#include "SpeedUp.h"
#include "PickupableObject.h"
#include "ObjectManager.h"
#include "ComponentIncludes.h"

SpeedUp::SpeedUp(const Vector2& pos) :
    PickupableObject(eSprite::Ball, pos, true, 100, 10) {
    m_f4Tint = XMFLOAT4(Colors::Yellow); //Make it green
    isPulled = false;
}

void SpeedUp::onPickup() {
    m_pPlayer->Speedup(20.0f);
    PickupableObject::onPickup();

}
//Play a fun noise



