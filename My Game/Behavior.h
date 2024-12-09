/// \file ObjectManager.h
/// \brief Interface for the object manager CObjectManager.

#pragma once

#include <list>

#include "Component.h"
#include "Common.h"
#include "Settings.h"
#include <vector>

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

protected:
    AbstractEnemy* enemy;
    list <std::function<bool()>> conditions;
    std::function<Vector2()> targetFunc;
    Vector2 target;
    float delay;
    float timeStarted;
    float timeElapsed;
    bool start = false;

public:
    Behavior(float period, float delay, AbstractEnemy* self); ///< Constructor.
    void AddCondition(std::function<bool()> condition);    ///<Add a condition to the Behavior. So it only triggers when the condition is true (kind of terrible)
    void SetTarget(std::function<Vector2()> targetFunc);
    virtual void BehaviorTrigger(); ///<Should be called every move update. Checks period to see if the action should be triggered
    virtual void BehaviorAction();  ///<What the behavior makes them do


}; //Behavior

//Series Behavior
//The idea is that this takes in a list of behaviors and preforms each of their actions after a period
//Can also take a custom period between each behavior (ie. 3 seconds, 4 seconds, 2 seconds, back to the first one)
//This will be so that an enemy can go between shooting different patterns... yeah
class SeriesBehavior :
    public Behavior {

public:
    SeriesBehavior(float delay, AbstractEnemy* self); ///< Constructor.
    ~SeriesBehavior();
    void BehaviorAction();  ///<What the behavior makes them do
    void BehaviorTrigger();
    void addPeriods(const std::initializer_list<float>& periods);  ///< The list of periods that the 
    void addBehavior(Behavior* behavior);

private:
    vector<Behavior*> behaviorList;
    float* periodList;
    int periodIndex;
    int behaviorIndex;
    int size;
    float currentPeriod;

    
}; //Series Behavior

//Operation Behavior
//The idea is that this takes in a function to just execute every time the behavior is executed
//Can be used for things like power upping every 2 seconds, or stuff along those lines
class OperationBehavior :
    public Behavior {

public:
    OperationBehavior(float period, float delay, AbstractEnemy* self, std::function<void()> op); ///< Constructor.
    void BehaviorAction();  ///<What the behavior makes them do

private:
    std::function<void()> operationFunction;

}; //Series Behavior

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
    StayInRangeBehavior(float speed, float innerRadius, float outerRadius, AbstractEnemy* self); ///< Constructor.
    void BehaviorAction();  ///<What the behavior makes them do

protected:
    float maxSpeed;     ///< The max speed the enemy will be in
    float innerRadius;  ///< The inner radius that the enemy will try to stay out of
    float outerRadius;  ///< The outer radius that if the enemy is in range of will go towards target
    const float inertiaFactor = 0.1f;   ///< The strength of inertia on the movement
}; //Follow Behavior

class RunAwayBehavior :
    public Behavior {

public:
    RunAwayBehavior(float speed, AbstractEnemy* self); ///< Constructor.
    void BehaviorAction();  ///<What the behavior makes them do

protected:
    float speed;
}; //Runaway Behavior

class ShootBehavior :
    public Behavior {

public:
    ShootBehavior(float period, float delay, float projectileSpeed, float projectileDamage, AbstractEnemy* self, projectileTypes type = projectileTypes::Basic); ///< Constructor.
    virtual void BehaviorAction();  ///<What the behavior makes them do
    void GetProjectile(std::function<projectileTypes()> projFunc);
protected:
    float projectileSpeed;
    float projDamage;
    std::function<projectileTypes()> projFunc;
    projectileTypes projType;
}; //Shoot Behavior


class LinearShoot :
    public ShootBehavior {

public:
    LinearShoot(float period, float delay, float projectileSpeed, float projectileDamage, AbstractEnemy* self, projectileTypes type = projectileTypes::Basic); ///< Constructor.
    void BehaviorAction();  ///<What the behavior makes them do
protected:
}; //Linear Shoot Behavior

class RadialShoot :
    public ShootBehavior {

public:
    RadialShoot(float period, float delay, float projectileSpeed, float projectileDamage, int numShots, int offset, AbstractEnemy* self, projectileTypes type = projectileTypes::Basic); ///< Constructor.
    void BehaviorAction();  ///<What the behavior makes them do
protected:
    int numShots;
    int startOffset;
}; //Radial Shoot Behavior


class ShotgunShoot :
    public ShootBehavior {

public:
    ShotgunShoot(float period, float delay, float projectileSpeed, float projectileDamage, int numShots, float spread, AbstractEnemy* self, projectileTypes type = projectileTypes::Basic); ///< Constructor.
    void BehaviorAction();  ///<What the behavior makes them do
protected:
    int numShots;
    float spread;
}; //Shotgun Shoot Behavior

class SpiralShoot : public ShootBehavior {
public:
    SpiralShoot(float period, float delay, float speed, float damage, AbstractEnemy* self, projectileTypes type, float angleIncrement);
    void BehaviorAction() override;

private:
    float angleIncrement;
    float currentAngle;
	float totalAngle;
};