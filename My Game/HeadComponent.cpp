/// \file HeadComponent.cpp

#include "HeadComponent.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"

HeadComponent::HeadComponent(const Vector2& pos, float cooldown, float damage, float speed, projectileTypes projType) :
    TurretComponent(pos, cooldown, damage, speed, projType) {

} //constructor

void HeadComponent::move() {
    
    Vector2 moveDirection = Vector2::Zero;

    if (m_pKeyboard->Down('W'))
        moveDirection.y += 1.0;
    if (m_pKeyboard->Down('A'))
        moveDirection.x -= 1.0;
    if (m_pKeyboard->Down('S'))
        moveDirection.y -= 1.0;
    if (m_pKeyboard->Down('D'))
        moveDirection.x += 1.0;

    moveDirection.Normalize();
    m_vPos += moveDirection * 250 * m_pTimer->GetFrameTime();

    TurretComponent::trigger();
    /*
    for (auto i : segmentList) {
        i->move();
    }
    */

} //move

//Determine if the component should "shoot"
void HeadComponent::trigger() {
    TurretComponent::trigger();
}

void HeadComponent::draw() {
    Segment::draw();
}

void HeadComponent::shoot(float degrees) {
    //Spawn projectile
    Projectile* proj = dynamic_cast<Projectile*>(m_pObjectManager->create(eGameObjects::Projectile, m_vPos));
    proj->m_direction = Vector2(cos(degrees), sin(degrees));
}

float HeadComponent::getTarget() {
    //Get the mouse pos
    //Call the function to get the degree diff between two points
    return GetDegrees(m_vPos, *m_mousePos);
}
