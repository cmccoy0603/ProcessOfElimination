#include "AbstractWeapon.h"
#include "ComponentIncludes.h"
#include <Timer.h>
#include "Player.h"
#include "Particle.h"
#include "ParticleEngine.h"

AbstractWeapon::AbstractWeapon(eGameObjects type, eSprite t, const Vector2& pos) : CObject(t, pos) {
    bodyId = m_pPlayer->bodyId;
    weaponType = type;
}

void AbstractWeapon::move() {
    //We also want to offset the position a projectile is spawned from to be a little off of the player
    //This will help (hopefully) with wall collisions
    //Get the normal position from the player to the mouse
    Vector2 mouseNorm = *m_mousePos - m_pPlayer->m_vPos;
    mouseNorm.Normalize();
    //Now offset it by 10 in the direction of the mouse
    m_vPos = m_pPlayer->m_vPos + (mouseNorm * 10);
    //When the left button is clicked. Or shoot button I guess
    for (ShotPattern* pattern : shots) {
        pattern->move();
    }
}