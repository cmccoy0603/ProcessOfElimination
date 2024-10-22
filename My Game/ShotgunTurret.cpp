/// \file ShotgunTurret.h

#include "ShotgunTurret.h"
#include "ComponentIncludes.h"
#include "Projectile.h"
#include "ObjectManager.h"

ShotgunTurret::ShotgunTurret(const Vector2& pos) :
    AutoTurret(pos, 2.0, 4, 225, projectileTypes::Basic) {
    //The angle that the tower can fire at
    addAngle({
        {30,150}
        });
} //constructor

void ShotgunTurret::shoot(float radians) {
    if (radians == NULL) {
        return;
    }
    //Find the target
    float degreesToTarget = XMConvertToDegrees(radians);
    float startDeg = degreesToTarget - spread;
    //Find the gap between each shot
    float degGap = (spread * 2) / numShots;
    Vector2 velocity;
    //Shoot all of the shots
    for (int i = 0; i < numShots; i++) {
        Projectile* proj = m_pObjectManager->createProjectile(eGameObjects::Projectile, m_vPos, this);

        //Get the radians of the current 
        float rads = XMConvertToRadians(startDeg + (degGap * i));

        Vector2 velocity = Vector2(cosf(rads), sinf(rads));
        velocity.Normalize();
        proj->m_direction = velocity;
        proj->m_speed = projSpeed;
        proj->m_damage = damage;
    }
}