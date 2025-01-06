/// \file Player.cpp
/// \brief Code for the game object class Player.

#include "Player.h"
#include "ComponentIncludes.h"
#include "ObjectManager.h"
#include "Rifle.h"
#include "Shotgun.h"
#include "TileManager.h"
#include <iostream>
#include "Sniper.h"
#include "PelletGun.h"
#include "BurstRifle.h"
#include "RapidRifle.h"
#include "RocketLauncher.h"
#include "BetterRifle.h"
#include "Common.h"
#include "UIManager.h"

Player::Player(const Vector2& pos) :
    LivingEntity(100, 00, m_speed, pos, eSprite::Player) {  // Pass Snake_head as the sprite for the head
    m_fXScale = 0.9;
    m_fYScale = 0.9;
    m_pPlayer = this;
	m_speed = 350.0f;
    team = teams::SNAKE;

    //Give the player a default gun for now
    heldItem = new Rifle(m_vPos);
    EquipWeapon(heldItem);

    /*
    Shotgun* Sgun = new Shotgun(m_vPos);
    EquipWeapon(Sgun);

	Sniper* Rgun = new Sniper(m_vPos);
	EquipWeapon(Rgun);

    PelletGun* Pgun = new PelletGun(m_vPos);
    EquipWeapon(Pgun);

    

    

	BetterRifle* Brifle = new BetterRifle(m_vPos);
	EquipWeapon(Brifle);
    */
    
} //constructor

void Player::createShape() {
    bodyId = b2CreateBody(worldId, &bodyDef);
    b2Circle circle = { {0, 0}, 15.0f };
    b2ShapeDef shapeDef = b2DefaultShapeDef();
    shapeDef.filter.categoryBits = collisionTypes::PlayerLayer;
    shapeDef.filter.maskBits = collisionTypes::Enemies | collisionTypes::EnemyProjectiles | collisionTypes::ActivePath | collisionTypes::Environment | collisionTypes::Sensor;    //the player collides with enviornment, enemies, and enemy projectiles
    b2CreateCircleShape(bodyId, &shapeDef, &circle);
    shapeCreated = true;

    for (auto const& i : equippedWeapons) {
        i->bodyId = bodyId;
    }
}

void Player::move() {
    dashTimer += m_pTimer->GetFrameTime();
    scrollTimer += m_pTimer->GetFrameTime();
    iFrameTimer += m_pTimer->GetFrameTime();
    slowTimer += m_pTimer->GetFrameTime();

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

    if (m_pKeyboard->TriggerDown(VK_SPACE) && dashTimer >= dashCooldown && DecreaseEnergy(5)) {
        dashing = true;
        dashTimer = 0.0;
        m_pAudio->play(eSound::Dash, Vector2::Zero, 0.5);
        startInvuln();
    }

    if (m_pKeyboard->TriggerDown('1')) {
        ChangeHeldWeapon(0);
    }
    if (m_pKeyboard->TriggerDown('2')) {
        ChangeHeldWeapon(1);
    }

    if (m_pKeyboard->TriggerDown('3')) {
        ChangeHeldWeapon(2);
    }

    if (m_pKeyboard->TriggerDown('4')) {
        ChangeHeldWeapon(3);
    }

    if (m_pKeyboard->TriggerDown('5')) {
        ChangeHeldWeapon(4);
    }

    if (m_pKeyboard->TriggerDown('6')) {
        ChangeHeldWeapon(5);
    }

    if (m_pKeyboard->TriggerDown('7')) {
        ChangeHeldWeapon(6);
    }

    if (m_pKeyboard->TriggerDown('8')) {
        ChangeHeldWeapon(7);
    }

    if (m_pKeyboard->TriggerDown('9')) {
        ChangeHeldWeapon(8);
    }

    if (m_pKeyboard->ScrollDown() || m_pKeyboard->ScrollUp()) {
        //We swap weapon
        if(scrollTimer >= scrollCooldown) {
            int slot;
            if (m_pKeyboard->ScrollUp()) {
                //either go currSlot -1 or equippedweapons.size()
                slot = currSlot - 1;
                slot = slot < 0 ? equippedWeapons.size() - 1 : slot;
            }
            else {
                //either go to currslot + 1 or 0
                slot = currSlot + 1;
                slot = slot >= equippedWeapons.size() ? 0 : slot;
            }
            ChangeHeldWeapon(slot);
        }
    }

    if ((m_pKeyboard->TriggerDown('Q') || m_pKeyboard->TriggerDown(VK_RBUTTON)) && energyrecharge > 0) {
        energy = energycap;
        energyrecharge--;
    }
    
    if (dashing && dashTimer >= dashDuration) {
        dashing = false;
        dashTimer = 0.0;
        endInvuln();
    }

    if (iFrame && iFrameTimer >= iFrameDuration) {
        iFrame = false;
        endInvuln();
    }

    Vector2 norm;
    float distance;

    if (dashing) {
        m_pVelocity = moveDirection * dashSpeed;
    }
    else {
        m_pVelocity = moveDirection * m_speed;
    }

    if (slowed && slowTimer > slowDuration) {
        slowed = false;
        m_f4Tint = Vector4(1.0, 1.0, 1.0, 1.0);
    }

    if (slowed) {
        m_pVelocity *= slowFactor;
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

void Player::CollisionResponse(CObject* obj) {
    LivingEntity::CollisionResponse(obj);
}

void Player::takeDamage(float amt) {
    if (!iFrame && !dashing) {
        iFrame = true;
        iFrameTimer = 0;
        startInvuln();
        //Decrease damage taken if the player has energy
        if (DecreaseEnergy(10)) {
            LivingEntity::takeDamage(amt / 2);
        }
        else {
            LivingEntity::takeDamage(amt);
        }
        
    }
    
}


void Player::onDeath() {
    
    kill();
    CCommon::SetGameState(GameState::GameOver);
    //LivingEntity::onDeath();
    //CCommon::SetGameState(GameState::GameOver);
    //printf("you died :(\n");  //make this do something later
    
}

void Player::ChangeHeldWeapon(int slot) {
    if (slot >= equippedWeapons.size()) {
        printf("No weapon in this slot");
        return;
    }
    currSlot = slot;
    heldItem = equippedWeapons.at(slot);
}
float Player::gethealth() const {
	return m_health;
}
void Player::Healing() {
	m_health += 10;
}
void Player::Energypot() {
	energy = std::min(energycap, energy + 10);
}
int Player::getrecharge() const {
	return energyrecharge;
}
void Player::incrementrecharge() {
    if (energyrecharge < 3) {
        energyrecharge++;
        //m_pUIManager->drawBattery();
    }
}
void Player::IncEnergycap() {
    energycap += 20;
    m_pUIManager->showUpgradeNotification(L"Energy Capacity Increased!");
    
}
void Player::upgradeHealthCap(float amount) {
    increaseHealthCap(amount);
    m_pUIManager->showUpgradeNotification(L"Max Health Increased!");
}
void Player::Speedup(float amount) {
    increaseSpeedCap(amount);
    m_pUIManager->showUpgradeNotification(L"Movement Speed Increased!");
}
float Player::getMaxHealth() const {
    return m_maxHealth;
}
float Player::getMaxEnergy() const {
    return energycap; 
}
void Player::setDamageModifier(float modifier) {
   damageModifier = modifier;
}
float Player::getDamageModifier() const {
    return damageModifier;
    m_pUIManager->showUpgradeNotification(L"Damage Increased!");
}
void Player::setCoolDownModifier(float modifier) {
    CooldownModifier = std::max(0.1f, modifier); // Ensure the cooldown modifier is at least 0.1f
}
float Player::getCoolDownModifier() const {
    return CooldownModifier;
}
//Teleports the player to a certain position
//Should be used rarely (if at all (DONT DO IT))
void Player::Teleport(Vector2 pos) {
    m_vPos = pos;
    b2Vec2 b2Pos = { pos.x, pos.y };
    b2Rot rot = b2Body_GetRotation(bodyId);
    b2Body_SetTransform(bodyId, b2Pos, rot);
}

bool Player::DecreaseEnergy(float amt) {
    //Unable to decrease energy
    if (energy - (amt*energyModifier) < 0) {
        //Shake the energy bar a little
        m_pUIManager->isShaking = true;
        m_pUIManager->shakeTime = 0.5f;
        m_pUIManager->shakeAmplitude = 1.5f;
        return false;
    }
    energy = std::fmax(0, energy - (amt * energyModifier));
    return true;
}

void Player::startInvuln() {
    b2ShapeId shapeId;
    b2Body_GetShapes(bodyId, &shapeId, 1);
    b2Filter newFilter = b2Shape_GetFilter(shapeId);
    newFilter.maskBits = collisionTypes::Environment | collisionTypes::ActivePath | collisionTypes::Sensor;
    newFilter.categoryBits = collisionTypes::Immune;
    b2Shape_SetFilter(shapeId, newFilter);
    m_f4Tint = Vector4(1.5, 1.5, 1.5, 1.0);
    m_fAlpha = 0.2;
}

void Player::endInvuln() {
    b2ShapeId shapeId;
    b2Body_GetShapes(bodyId, &shapeId, 1);
    b2Filter newFilter = b2Shape_GetFilter(shapeId);
    newFilter.maskBits = collisionTypes::Environment | collisionTypes::Enemies | collisionTypes::EnemyProjectiles | collisionTypes::ActivePath | collisionTypes::Sensor;
    newFilter.categoryBits = collisionTypes::PlayerLayer;
    b2Shape_SetFilter(shapeId, newFilter);
    m_f4Tint = Vector4(1.0, 1.0, 1.0, 1.0);
    m_fAlpha = 1.0;
}

void Player::slow() {
    slowed = true;
    slowTimer = 0.0;
    m_f4Tint = Vector4(0.0, 1.0, 0.0, 1.0);
}
bool Player::hasBatteries() const {
    return energyrecharge > 0;
}
void Player::consumeBattery() {
    if (energyrecharge > 0) {
        energyrecharge--;

    }
}

void Player::buff() {
    BurstRifle* Bgun = new BurstRifle(m_vPos);
    EquipWeapon(Bgun);

    RapidRifle* rapidGun = new RapidRifle(m_vPos);
    EquipWeapon(rapidGun);

    incrementrecharge();
    Speedup(30);
    IncEnergycap();
    increaseHealthCap(20);
}