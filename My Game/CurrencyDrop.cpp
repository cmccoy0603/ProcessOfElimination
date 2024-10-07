#include "CurrencyDrop.h"

#include "PickupableObject.h"
#include "ObjectManager.h"
#include "ComponentIncludes.h"

CurrencyDrop::CurrencyDrop(eSprite sprite, const Vector2& pos) :
    PickupableObject(sprite, pos, true, 100, 10) {
}

void CurrencyDrop::onPickup() {
    //TODO: Actually increase the amount of money the player has


    PickupableObject::onPickup();
}