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
    m_vPos = m_pPlayer->m_vPos;
    //When the left button is clicked. Or shoot button I guess
    for (ShotPattern* pattern : shots) {
        pattern->move();
    }
}