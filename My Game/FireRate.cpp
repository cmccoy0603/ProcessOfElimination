#include "FireRate.h"
#include "Player.h"
#include "ComponentIncludes.h"

FireRateUpgrade::FireRateUpgrade(const Vector2& pos) :
    PickupableObject(eSprite::Ball, pos, true, 100, 10) {
    m_f4Tint = XMFLOAT4(Colors::Orange);
    isPulled = true;
}

void FireRateUpgrade::onPickup() {
    m_pPlayer->setCoolDownModifier(m_pPlayer->getCoolDownModifier() - 0.02f);
    m_pUIManager->showUpgradeNotification(L"Fire Rate Increased!");
    PickupableObject::onPickup();
    // Play a fun noise or effect if needed
}
