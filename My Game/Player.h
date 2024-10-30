/// \file Player.h
/// \brief Interface for the game object class CObject.

#pragma once

#include <list>

#include "Object.h"
#include "LivingE.h"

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

protected:
    float maxHealth = 500.0;
    float currentHealth = 100.0;

    float fireRate = 0.2;   //minimum ammount of time between shots
    float fireTimer = fireRate;  //time since the last shot

    Vector2 facing = Vector2::Zero; //vector to the direction the player is facing
    Vector2 moveDirection = Vector2::Zero;    //the direction the player will move by this frame

public:
    Player(const Vector2& pos); ///< Constructor.

    void Shoot();

    void move(); 
    void CollisionResponse(const BoundingBox&, const Vector2&, CObject*);

    Rifle* rifle;

    void takeDamage(int);
    void death();
}; //Player