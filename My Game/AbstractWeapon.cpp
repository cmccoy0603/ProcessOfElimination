#include "AbstractWeapon.h"
#include "ComponentIncludes.h"
#include <Timer.h>
#include "Player.h"
#include "Particle.h"
#include "ParticleEngine.h"

AbstractWeapon::AbstractWeapon(eSprite t, const Vector2& pos, float cooldown, float damage, float energyCost) : CObject(t, pos) {
    this->cooldown = cooldown;
    this->damage = damage;
    this->energyCost = energyCost;
    bodyId = m_pPlayer->bodyId;
    shotTime = m_pTimer->GetTime();
    srand(time(NULL));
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
        printf("Not enough energy to shoot! %f\n", m_pPlayer->energy);
        return;
    }

    // Drain energy

    m_pPlayer->DecreaseEnergy(energyCost);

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

    for (int i = 0; i < 5; i++) {
        float randf = static_cast <float> (rand()) / static_cast <float> (RAND_MAX); //random number from 0.0 to 1.0
        float randomOffset = static_cast <float> (rand()) / static_cast <float> (RAND_MAX); //random number from 0.0 to 1.0
        randomOffset *= PI / 2.0;   //random number from 0.0 to PI/2
        randomOffset -= PI / 4.0;   //random number from -PI/4 to PI/4

        LParticleDesc2D d;
        d.m_nSpriteIndex = (UINT)eSprite::Fragment;
        d.m_vPos = m_vPos;
        d.m_fLifeSpan = 0.5f;
        d.m_fMaxScale = 1.0f;
        d.m_fScaleInFrac = 0.2f;
        d.m_fFadeOutFrac = 0.9f;
        Vector2 direction = Vector2(cos(radians + randomOffset), sin(radians + randomOffset));
        direction.Normalize();
        d.m_vVel = direction * (200.0 + 100.0*randf);
        d.m_vAccel = -direction * 5.0;
        d.m_fRoll = radians + randomOffset - PI/4.0;
        m_pParticleEngine->create(d); //create particle
    }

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