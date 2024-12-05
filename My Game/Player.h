/// \file Player.h
/// \brief Interface for the game object class CObject.

#pragma once

#include <list>
#include <vector>

#include "Object.h"
#include "LivingE.h"
#include "AbstractWeapon.h"

using namespace std;

/// \brief The game object. 
///
/// Player is the abstract representation of an object.

class Player :
    public LivingEntity
{   
    friend class CObjectManager;

private:
    float speed = 350.0f;    // movement speed

    bool dashing = false;   //currently performing a dash
    float dashSpeed = 900.0;   //speed while dashing
    float dashDuration = 0.25;   //time that a dash is active for
    float dashCooldown = 2.0;   //minimum time between dashes
    float dashTimer = dashCooldown; //time since last dash

    bool iFrame = false;
    float iFrameDuration = 0.3;
    float iFrameTimer = iFrameDuration;

    bool slowed = false;
    float slowFactor = 0.5;
    float slowDuration = 1.0;
    float slowTimer = slowDuration;

    int energyrecharge = 0;
    float energycap = 50;
    float maxhealth;
    float damageModifier = 1.0f;
    float energyModifier = 1.0f;
protected:
    Vector2 facing = Vector2::Zero; //vector to the direction the player is facing
    Vector2 moveDirection = Vector2::Zero;    //the direction the player will move by this frame

    vector<AbstractWeapon*> equippedWeapons;
    int currentWeaponIndex = 0; ///<Contains the index of the current equipped weapon
    AbstractWeapon* heldItem = nullptr;

public:
    Player(const Vector2& pos); ///< Constructor.
    void createShape();
    float energy = energycap;   //current energy level
    
    float gethealth() const;
	int getrecharge() const;
	void incrementrecharge();
    void IncEnergycap();
	void Healthup();
    float getMaxHealth() const;
    float getMaxEnergy() const;
    //void Shoot();
    void upgradeHealthCap(float amount);
    void EquipWeapon(AbstractWeapon* weapon) { equippedWeapons.push_back(weapon); }
    void ChangeHeldWeapon(int slot);

    void DecreaseEnergy(float amt);

    void move(); 
    void CollisionResponse(CObject*);

    void startInvuln();
    void endInvuln();

    void rechargeEnergy() { energy = energycap; }
    float getDamageModifier() const;
    void setDamageModifier(float modifier);
    void changeEnergyModifier(float amt) { std::fmax(0, energyModifier += amt); }
    void onDeath();

    void Teleport(Vector2 pos);
    void slow();
}; //Player