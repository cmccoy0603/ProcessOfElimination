#include "DamageUp.h"
#include "Player.h"
#include "ComponentIncludes.h"

DamageUpgrade::DamageUpgrade(const Vector2& pos) :
    PickupableObject(eSprite::Ball, pos, true, 100, 10) {
    m_f4Tint = XMFLOAT4(Colors::Purple); 
    isPulled = false;
}

void DamageUpgrade::onPickup() {
    m_pPlayer->setDamageModifier(m_pPlayer->getDamageModifier() + 0.2f);
    PickupableObject::onPickup();
    // Play a fun noise or effect if needed
}
