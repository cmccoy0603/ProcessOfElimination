/// \file Player.h
/// \brief Interface for the game object class CObject.

#pragma once

#include <list>
#include <vector>

#include "Object.h"
#include "LivingE.h"
#include "AbstractWeapon.h"
#include "PathSensor.h"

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
    float dashCooldown = 1.25;   //minimum time between dashes
    float dashTimer = dashCooldown; //time since last dash

    float scrollCooldown = .5f;
    float scrollTimer = scrollCooldown;
    int currSlot = 0;

    bool iFrame = false;
    float iFrameDuration = 0.6;
    float iFrameTimer = iFrameDuration;

    float slowFactor = 0.5f;
    float slowTimer = 0;
    float slowDuration = 1.0f;
    bool slowed = false;

    int energyrecharge = 1;
    float energycap = 75;
    float maxhealth;
    float damageModifier = 1.0f;
    float energyModifier = 1.0f;
	float CooldownModifier = 1.0f;
protected:
    Vector2 facing = Vector2::Zero; //vector to the direction the player is facing
    Vector2 moveDirection = Vector2::Zero;    //the direction the player will move by this frame

    vector<AbstractWeapon*> equippedWeapons;
    int currentWeaponIndex = 0; ///<Contains the index of the current equipped weapon
    AbstractWeapon* heldItem = nullptr;

    vector<PathSensor*> roomSensors;

public:
    Player(const Vector2& pos); ///< Constructor.
    void createShape();
    float energy = energycap;   //current energy level
    
    void takeDamage(float amount);

    float gethealth() const;
	int getrecharge() const;
    void decrementRecharge() { energyrecharge = std::clamp(energyrecharge - 1, 0, 3); }
    AbstractWeapon* getHeldWeapon() { return heldItem; }
	void incrementrecharge();
    void IncEnergycap();
	void Healing();
    void Energypot();
    void Speedup(float amount);
    float getMaxHealth() const;
    float getMaxEnergy() const;
    void consumeBattery();
    bool hasBatteries() const;
    //void Shoot();
    void upgradeHealthCap(float amount);
    void EquipWeapon(AbstractWeapon* weapon) { equippedWeapons.push_back(weapon); }
    void ChangeHeldWeapon(int slot);

    bool DecreaseEnergy(float amt);     ///<Returns true if it was able, or false if the player doesn't have enough energy

    void move(); 
    void CollisionResponse(CObject*);

    void startInvuln();
    void endInvuln();

    void rechargeEnergy() { energy = energycap; }
    float getDamageModifier() const;
    void setDamageModifier(float modifier);
    float getCoolDownModifier() const;
    void setCoolDownModifier(float modifier);
    void changeEnergyModifier(float amt) { energyModifier = std::fmax(.1, energyModifier += amt); }
    void onDeath();

    void Teleport(Vector2 pos);
    void slow();

    void buff();
}; //Player