#include "RenewableBattery.h"
#include "ObjectManager.h"
#include "ComponentIncludes.h"

RenewableBattery::RenewableBattery(const Vector2& pos) :
    PickupableObject(eSprite::Battery_Icon, pos, true, 100, 10) {
    m_fXScale = 0.3f;
    m_fYScale = 0.3f;
    m_f4Tint = XMFLOAT4(Colors::Red); //Make it green
    isPulled = false;
}

void RenewableBattery::onPickup() {
    m_pPlayer->changeEnergyModifier(-.1f);
    m_pUIManager->showUpgradeNotification(L"Energy Costs Reduced!");
    PickupableObject::onPickup();

}
//Play a fun noise



