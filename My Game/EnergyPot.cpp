#include "EnergyPot.h"
#include "PickupableObject.h"
#include "ObjectManager.h"
#include "ComponentIncludes.h"

EnergyPot::EnergyPot(const Vector2& pos) :
    PickupableObject(eSprite::EnergyPotion, pos, true, 100, 10) {
    isPulled = false;
    
}

void EnergyPot::onPickup() {
    m_pPlayer->Energypot(); // Heal the player
    PickupableObject::onPickup();
    // Play a fun noise
}