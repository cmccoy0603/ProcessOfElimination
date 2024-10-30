/// \file Player.cpp
/// \brief Code for the game object class Player.

#include "Player.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"
#include "Rifle.h"

Player::Player(const Vector2& pos) :
    LivingEntity(maxHealth, 0, speed, pos, eSprite::Snake_head) {  // Pass Snake_head as the sprite for the head
    m_fXScale = 0.25;
    m_fYScale = 0.25;
    m_pPlayer = this;
} //constructor

void Player::move() {
	CObject::move();

    fireTimer += m_pTimer->GetFrameTime();
    dashTimer += m_pTimer->GetFrameTime();

    facing = *m_mousePos - m_vPos;
    facing.Normalize();
    m_fRoll = atan2(facing.y, facing.x);  //set the sprites rotation to match

    if (!dashing) {
        moveDirection = Vector2::Zero;
        if (m_pKeyboard->Down('W')) { moveDirection += Vector2(0, 1); }
        if (m_pKeyboard->Down('A')) { moveDirection += Vector2(-1, 0); }
        if (m_pKeyboard->Down('S')) { moveDirection += Vector2(0, -1); }
        if (m_pKeyboard->Down('D')) { moveDirection += Vector2(1, 0); }
        moveDirection.Normalize();
    }

    if (m_pKeyboard->TriggerDown(VK_SPACE) && dashTimer >= dashCooldown) {
        dashing = true;
        collisionActive = false;
        dashTimer = 0.0;
        m_f4Tint = Vector4(1.5, 1.5, 1.5, 1.0);
        m_fAlpha = 0.2;
    }

    if (dashing && dashTimer >= dashDuration) {
        dashing = false;
        collisionActive = true;
        dashTimer = 0.0;
        m_f4Tint = Vector4(1.0, 1.0, 1.0, 1.0);
        m_fAlpha = 1.0;
    }

    if (dashing) {
        m_vPos += moveDirection * dashSpeed * m_pTimer->GetFrameTime();
    }
    else {
        m_vPos += moveDirection * speed * m_pTimer->GetFrameTime();
    }

    if (m_pKeyboard->Down(VK_LBUTTON)) {
        Shoot();
    }
    
} //move

void Player::Shoot() {
    if (fireTimer >= fireRate) {
        Projectile* proj = m_pObjectManager->createProjectile(eGameObjects::Projectile, m_vPos, this);
        proj->m_direction = facing;
        proj->m_speed = 1000.0;
        proj->m_damage = 5.0;
        
        fireTimer = 0.0;
    }
}

void Player::CollisionResponse(const BoundingBox& b, const Vector2& v, CObject* obj) {
    if (!dashing) {
        CObject::CollisionResponse(b, v, obj);
    }
}

void Player::death() {
    printf("you died :(\n");  //make this do something later
}
