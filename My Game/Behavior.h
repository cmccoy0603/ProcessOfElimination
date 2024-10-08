/// \file ObjectManager.h
/// \brief Interface for the object manager CObjectManager.

#pragma once

#include <list>

#include "Component.h"
#include "Common.h"
#include "Settings.h"

using namespace std;

/// \brief The base Behavior. These are funky
///
/// 

class Behavior :
    public LComponent,
    public CCommon,
    public LSettings {

    friend class AbstractEnemy;

private:
    float period;
    float delay;
    float timeStarted;
    float timeElapsed;
    bool start = false;

protected:
    AbstractEnemy* enemy;
    list <std::function<bool()>> conditions;
    std::function<Vector2()> targetFunc;
    Vector2 target;

public:
    Behavior(float period, float delay, AbstractEnemy* self); ///< Constructor.
    void AddCondition(std::function<bool()> condition);    ///<Add a condition to the Behavior. So it only triggers when the condition is true (kind of terrible)
    void SetTarget(std::function<Vector2()> targetFunc);
    void BehaviorTrigger(); ///<Should be called every move update. Checks period to see if the action should be triggered
    virtual void BehaviorAction();  ///<What the behavior makes them do


}; //Behavior

//Follow Behavior

class FollowBehavior :
    public Behavior {

public:
    FollowBehavior(float speed, AbstractEnemy* self); ///< Constructor.
    void BehaviorAction();  ///<What the behavior makes them do

protected:
    float speed;
}; //Follow Behavior

class StayInRangeBehavior :
    public Behavior {

public:
    StayInRangeBehavior(float speed, float innerRadius, float outerRadius, float stillZone, AbstractEnemy* self); ///< Constructor.
    void BehaviorAction();  ///<What the behavior makes them do

protected:
    float maxSpeed;     ///< The max speed the enemy will be in
    float innerRadius;  ///< The inner radius that the enemy will try to stay out of
    float outerRadius;  ///< The outer radius that if the enemy is in range of will go towards target
    float stillZoneWidth;    ///< The width of the zone where the enemy will not move.
    const float inertiaFactor = 0.1f;   ///< The strength of inertia on the movement
}; //Follow Behavior

class ShootBehavior :
    public Behavior {

public:
    ShootBehavior(float period, float delay, float projectileSpeed, AbstractEnemy* self, projectileTypes type = projectileTypes::Basic); ///< Constructor.
    virtual void BehaviorAction();  ///<What the behavior makes them do
    void GetProjectile(std::function<projectileTypes()> projFunc);
protected:
    float projectileSpeed;
    std::function<projectileTypes()> projFunc;
    projectileTypes projType;
}; //Shoot Behavior


class LinearShoot :
    public ShootBehavior {

public:
    LinearShoot(float period, float delay, float projectileSpeed, AbstractEnemy* self, projectileTypes type = projectileTypes::Basic); ///< Constructor.
    void BehaviorAction();  ///<What the behavior makes them do
protected:
}; //Linear Shoot Behavior

class RadialShoot :
    public ShootBehavior {

public:
    RadialShoot(float period, float delay, float projectileSpeed, int numShots, AbstractEnemy* self, projectileTypes type = projectileTypes::Basic); ///< Constructor.
    void BehaviorAction();  ///<What the behavior makes them do
protected:
    int numShots;
}; //Radial Shoot Behavior


class ShotgunShoot :
    public ShootBehavior {

public:
    ShotgunShoot(float period, float delay, float projectileSpeed, int numShots, float spread, AbstractEnemy* self, projectileTypes type = projectileTypes::Basic); ///< Constructor.
    void BehaviorAction();  ///<What the behavior makes them do
protected:
    int numShots;
    float spread;
}; //Shotgun Shoot Behavior