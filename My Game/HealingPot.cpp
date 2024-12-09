#include "HealingPot.h"
#include "PickupableObject.h"
#include "ObjectManager.h"
#include "ComponentIncludes.h"

HealthPot::HealthPot(const Vector2& pos) :
    PickupableObject(eSprite::HealthPotion, pos, true, 100, 10) {
    isPulled = false;
}

void HealthPot::onPickup() {
    m_pPlayer->heal(healAmount); // Heal the player
    PickupableObject::onPickup();
    // Play a fun noise
}