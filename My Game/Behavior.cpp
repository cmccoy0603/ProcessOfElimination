/// \file Behavior.cpp
/// \brief Code for the base Behavior object

#include "Behavior.h"
#include "ComponentIncludes.h"
#include "Behavior.h"
#include "ObjectManager.h"

Behavior::Behavior(float period, float delay, AbstractEnemy* self) {
	this->period = period;
	this->delay = delay;
	enemy = self;
	if (delay == 0) {
		start = true;
	}
	timeStarted = m_pTimer->GetTime();
	timeElapsed = 0;
}

void Behavior::AddCondition(std::function<bool()> condition) {
	conditions.push_back(condition);
}

void Behavior::SetTarget(std::function<Vector2()> targetFunc) {
	this->targetFunc = targetFunc;
}

void Behavior::BehaviorTrigger() {
	if (!start && m_pTimer->GetTime() >= (timeStarted + delay)) {
		start = true;
		return;
	}
	//The condition isn't met for the behavior to be executed
	for (auto i = conditions.begin(); i != conditions.end(); i++) {
		//Checks all conditions and if any of them is false, don't run the behavior.
		if (!(*i)()) {
			return;
		}
	}
	
	timeElapsed += m_pTimer->GetFrameTime();
	if (timeElapsed >= period) {
		BehaviorAction();
		timeElapsed = 0;
	}
}

void Behavior::BehaviorAction() {
	//Yeah
	printf("Yeah\n");
}


//Follow Behavior
FollowBehavior::FollowBehavior(float speed, AbstractEnemy* self) : Behavior(0,0, self) {
	this->speed = speed;
}

void FollowBehavior::BehaviorAction() {
	//Go towards the target
	Vector2 velocity = targetFunc() - enemy->m_vPos;
	velocity.Normalize();
	enemy->m_vPos += velocity * speed * m_pTimer->GetFrameTime();
}

//Run away Behavior
RunAwayBehavior::RunAwayBehavior(float speed, AbstractEnemy* self) : Behavior(0, 0, self) {
	this->speed = speed;
}

void RunAwayBehavior::BehaviorAction() {
	//Go Away the target
	Vector2 velocity = -(targetFunc() - enemy->m_vPos);
	velocity.Normalize();
	enemy->m_vPos += velocity * speed * m_pTimer->GetFrameTime();
}

//Shoot Behavior
ShootBehavior::ShootBehavior(float period, float delay, float speed, AbstractEnemy* self, projectileTypes type) : Behavior(period, delay, self) {
	this->projectileSpeed = speed;
	projType = type;
}

void ShootBehavior::BehaviorAction() {
	printf("Yeah\n");
}

void ShootBehavior::GetProjectile(std::function<projectileTypes()> projFunc) {
	this->projFunc = projFunc;
}

//Default linear shoot (just goes toward target)
LinearShoot::LinearShoot(float period, float delay, float speed, AbstractEnemy* self, projectileTypes type) : ShootBehavior(period, delay, speed, self, type) {

}

void LinearShoot::BehaviorAction() {
	Projectile* proj = dynamic_cast<Projectile*>(m_pObjectManager->create(eGameObjects::Projectile, enemy->m_vPos));

	Vector2 velocity = targetFunc() - enemy->m_vPos;
	velocity.Normalize();
	proj->m_direction = velocity;
	proj->m_speed = 200;
	proj->m_damage = 5;
}


//Radiates from all directions from entity
RadialShoot::RadialShoot(float period, float delay, float speed, int numShots, AbstractEnemy* self, projectileTypes type) : ShootBehavior(period, delay, speed, self, type) {
	this->numShots = numShots;
}

void RadialShoot::BehaviorAction() {
	//Suffer.
	float degreeBetween = 360.0 / numShots;
	float degs = 0;
	Vector2 velocity;
	for (int i = 0; i < numShots; i++) {
		Projectile* proj = dynamic_cast<Projectile*>(m_pObjectManager->create(eGameObjects::Projectile, enemy->m_vPos));
		
		float rads = XMConvertToRadians(degs + (degreeBetween * i));

		Vector2 velocity = Vector2(cosf(rads), sinf(rads));
		velocity.Normalize();
		proj->m_direction = velocity;
		proj->m_speed = projectileSpeed;
		proj->m_damage = 5;
	}
}

//Shoots at target for number of shots spread around the spread
ShotgunShoot::ShotgunShoot(float period, float delay, float speed, int numShots, float spread, AbstractEnemy* self, projectileTypes type) : ShootBehavior(period, delay, speed, self, type) {
	this->numShots = numShots;
	this->spread = spread;
}

void ShotgunShoot::BehaviorAction() {
	//Find the target
	float degreesToTarget = XMConvertToDegrees(GetRadians(enemy->m_vPos, targetFunc()));
	float startDeg = degreesToTarget - spread;
	//Find the gap between each shot
	float degGap = (spread * 2) / numShots;
	Vector2 velocity;
	//Shoot all of the shots
	for (int i = 0; i < numShots; i++) {
		Projectile* proj = dynamic_cast<Projectile*>(m_pObjectManager->create(eGameObjects::Projectile, enemy->m_vPos));

		//Get the radians of the current 
		float rads = XMConvertToRadians(startDeg + (degGap * i));

		Vector2 velocity = Vector2(cosf(rads), sinf(rads));
		velocity.Normalize();
		proj->m_direction = velocity;
		proj->m_speed = projectileSpeed;
		proj->m_damage = 5;
	}
}