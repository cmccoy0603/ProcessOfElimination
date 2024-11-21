#include "AbstractWeapon.h"
#include "ComponentIncludes.h"
#include <Timer.h>
#include "Player.h"

AbstractWeapon::AbstractWeapon(eSprite t, const Vector2& pos, float cooldown, float damage, float energyCost) : CObject(t, pos) {
    this->cooldown = cooldown;
    this->damage = damage;
    this->energyCost = energyCost;
    bodyId = m_pPlayer->bodyId;
    shotTime = m_pTimer->GetTime();
}

void AbstractWeapon::move() {
    m_vPos = m_pPlayer->m_vPos;
    //When the left button is clicked. Or shoot button I guess
    if (m_pKeyboard->Down(VK_LBUTTON)) {
        if ((m_pTimer->GetTime() - shotTime) >= cooldown) {
            shoot();
        }
    }
}

void AbstractWeapon::shoot() {
    if (m_pPlayer->energy < energyCost) {
        printf("Not enough energy to shoot!\n");
        return;
    }

    // Drain energy
    m_pPlayer->energy -= energyCost;

    // Reset the shot time
    shotTime = m_pTimer->GetTime();

    // Get the vector to the mouse position
    float radians = GetRadians(m_vPos, *m_mousePos);

    // Activate all onShoot effects
    for (auto i = onShootEffects.begin(); i != onShootEffects.end(); i++) {
        // Activate the effect
        (*i)(radians);
    }

    m_pAudio->play(eSound::Shoot, Vector2::Zero, 0.5);

    // Now fire the weapon
    fireInTheHole(radians);
}

//Spawn the projectiles/do what the weapon does after firing
//Takes in the radians for which direction the weapon is shooting in
void AbstractWeapon::fireInTheHole(float rads) {
    //Needs to be overriden by children
    for (ShotPattern* pat : shots) {
        pat->onShoot(rads);
    }
}