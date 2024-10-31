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
    float speed = 500.0;    // movement speed

    bool dashing = false;   //currently performing a dash
    float dashSpeed = 1200.0;   //speed while dashing
    float dashDuration = 0.25;   //time that a dash is active for
    float dashCooldown = 2.0;   //minimum time between dashes
    float dashTimer = dashCooldown; //time since last dash
	//float energy = 100.0;   //current energy level
	//float energyDrain = 10.0;   //energy drained per second while dashing

protected:
    Vector2 facing = Vector2::Zero; //vector to the direction the player is facing
    Vector2 moveDirection = Vector2::Zero;    //the direction the player will move by this frame

    vector<AbstractWeapon*> equippedWeapons;
    int currentWeaponIndex = 0; ///<Contains the index of the current equipped weapon
    AbstractWeapon* heldItem = nullptr;

public:
    Player(const Vector2& pos); ///< Constructor.
    float energy = 100.0;   //current energy level
    float energyDrain = 10.0;   //energy drained per second while dashing

    //void Shoot();

    void EquipWeapon(AbstractWeapon* weapon) { equippedWeapons.push_back(weapon); }
    void ChangeHeldWeapon(int slot);

    void move(); 
    void CollisionResponse(const BoundingBox&, const Vector2&, CObject*);

    void onDeath();
}; //Player