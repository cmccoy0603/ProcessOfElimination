/// \file Player.cpp
/// \brief Code for the game object class Player.

#include "Player.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"
#include "Rifle.h"
#include "Shotgun.h"
#include <iostream>
#include "Sniper.h"
#include "Burst.h"
Player::Player(const Vector2& pos) :
    LivingEntity(100, 00, speed, pos, eSprite::Snake_head) {  // Pass Snake_head as the sprite for the head
    m_fXScale = 0.25;
    m_fYScale = 0.25;
    m_pPlayer = this;
	
    //Give the player a default gun for now
    heldItem = new Rifle(m_vPos);
    EquipWeapon(heldItem);

    Shotgun* Sgun = new Shotgun(m_vPos);
    EquipWeapon(Sgun);

	Sniper* Rgun = new Sniper(m_vPos);
	EquipWeapon(Rgun);

	Burst* Bgun = new Burst(m_vPos);
	EquipWeapon(Bgun);
    
} //constructor

void Player::move() {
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

    if (m_pKeyboard->TriggerDown('1')) {
        ChangeHeldWeapon(1);
    }
    if (m_pKeyboard->TriggerDown('2')) {
        ChangeHeldWeapon(2);
    }
    if (m_pKeyboard->TriggerDown('3')) {
        ChangeHeldWeapon(3);
    }
    if (m_pKeyboard->TriggerDown('4')) {
        ChangeHeldWeapon(4);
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
	if (m_pKeyboard->TriggerDown('Q') && energyrecharge > 0 ) {
        energy = 100;
		energyrecharge--;
	}

    heldItem->move();
    
    LivingEntity::move();
} //move

/*
void Player::Shoot() {
    if (fireTimer >= fireRate) {
        Projectile* proj = m_pObjectManager->createProjectile(eGameObjects::Projectile, m_vPos, this);
        proj->m_direction = facing;
        proj->m_speed = 1000.0;
        proj->m_damage = 5.0;
        
        fireTimer = 0.0;
    }
}
*/

void Player::CollisionResponse(const BoundingBox& b, const Vector2& v, CObject* obj) {
    if (!dashing) {
        if (Projectile* proj = dynamic_cast<Projectile*>(obj); proj && proj->team != team) {
            if (energy > 0) {
                takeDamage(proj->m_damage / 2);
                energy -= 10;
            }
            else {
                takeDamage(proj->m_damage);
            }
        }
        else {
            LivingEntity::CollisionResponse(b, v, obj);
        }
    }
    }


void Player::onDeath() {
    printf("you died :(\n");  //make this do something later
    LivingEntity::onDeath();
}

void Player::ChangeHeldWeapon(int slot) {
    if (slot > equippedWeapons.size()) {
        printf("No weapon in this slot");
        return;
    }
    int index = slot - 1;
    heldItem = equippedWeapons.at(index);
}
float Player::getheatlh() const {
	
    
	return m_health;
}
int Player::getrecharge() const {


	return energyrecharge;
}
void Player::incrementrecharge() {
    if (energyrecharge < 3) {
        energyrecharge++;
    }
}