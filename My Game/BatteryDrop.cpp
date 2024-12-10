#include "BatteryDrop.h"
#include "UIManager.h"
#include "PickupableObject.h"
#include "ObjectManager.h"
#include "ComponentIncludes.h"

BatteryDrop::BatteryDrop(const Vector2& pos) :
    PickupableObject(eSprite::Battery_Icon, pos, true, 100, 10) {
	m_fXScale = 0.3f;
	m_fYScale = 0.3f;
    isPulled = true;
    m_f4Tint = Vector4(0.4,1.0,0.4,1.0); //Make it green
}

void BatteryDrop::onPickup() {
    if (m_pPlayer->getrecharge() < 3) {
        m_pPlayer->incrementrecharge();
        //m_pUIManager->drawBattery();
        PickupableObject::onPickup();
    }
    //Play a fun noise


   // PickupableObject::onPickup();
}