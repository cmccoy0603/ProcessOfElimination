#include "FireRate.h"
#include "Player.h"
#include "ComponentIncludes.h"

FireRateUpgrade::FireRateUpgrade(const Vector2& pos) :
    PickupableObject(eSprite::Ball, pos, true, 100, 10) {
    m_f4Tint = XMFLOAT4(Colors::Orange);
    isPulled = false;
}

void FireRateUpgrade::onPickup() {
    m_pPlayer->setCoolDownModifier(m_pPlayer->getCoolDownModifier() - 0.02f);
    PickupableObject::onPickup();
    // Play a fun noise or effect if needed
}
