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
}


//Follow Behavior
FollowBehavior::FollowBehavior(float speed, AbstractEnemy* self) : Behavior(0,0, self) {
	this->speed = speed;
}

void FollowBehavior::BehaviorAction() {
	//Go towards the target
	Vector2 velocity = targetFunc() - enemy->m_vPos;
	velocity.Normalize();
	enemy->SetVelocity(velocity * speed);
}

//Series Behavior
SeriesBehavior::SeriesBehavior(float delay, AbstractEnemy* self) : Behavior(0, delay, self) {
	periodIndex = 0;
	behaviorIndex = 0;
	currentPeriod = 10;
	size = 0;

}

SeriesBehavior::~SeriesBehavior() {
	delete[] periodList;
	for(Behavior* var : behaviorList) {
		delete var;
	}
	behaviorList.clear();
}

void SeriesBehavior::BehaviorTrigger() {
	//Same thing where we want to wait for the delay to be waited for
	if (!start && m_pTimer->GetTime() >= (timeStarted + delay)) {
		start = true;
		return;
	}

	//Then check if all the conditions are met
	for (auto i = conditions.begin(); i != conditions.end(); i++) {
		//Checks all conditions and if any of them is false, don't run the behavior.
		if (!(*i)()) {
			return;
		}
	}

	timeElapsed += m_pTimer->GetFrameTime();
	if (timeElapsed >= currentPeriod) {
		BehaviorAction();
		timeElapsed = 0;
	}
}

void SeriesBehavior::BehaviorAction() {
	//Activate the current index's behavior
	behaviorList.at(behaviorIndex)->BehaviorAction();
	
	//Then update the current index
	periodIndex = ((periodIndex + 1) % size);
	behaviorIndex = ((behaviorIndex + 1) % behaviorList.size());
	currentPeriod = periodList[periodIndex];
	//Some line after
}

void SeriesBehavior::addPeriods(const std::initializer_list<float>& periods) {
	//Get the size of the array
	size = periods.size();
	periodList = new float[size];
	
	std::copy(periods.begin(), periods.end(), periodList);

	currentPeriod = periodList[0];
	periodIndex = 0;
	
}
void SeriesBehavior::addBehavior(Behavior* behavior) {
	behaviorList.push_back(behavior);
}


//Operation behavior
OperationBehavior::OperationBehavior(float period, float delay, AbstractEnemy* self, std::function<void()> op) : Behavior(period, delay, self) {
	operationFunction = op;
}

void OperationBehavior::BehaviorAction() {
	operationFunction();
}

//Stay in range behavior
StayInRangeBehavior::StayInRangeBehavior(float speed, float innerRadius, float outerRadius, AbstractEnemy* self) : Behavior(0, 0, self) {
	maxSpeed = speed;
	this->innerRadius = innerRadius;
	this->outerRadius = outerRadius;
}

void StayInRangeBehavior::BehaviorAction() {
	//Get the vector to the target
	Vector2 direction = targetFunc() - enemy->m_vPos;
	float distance = direction.Length();
	direction.Normalize();

	Vector2 velocity = enemy->GetVelocity();
	float speed = 0.0f;

	//Outside of follow distance
	if (distance > outerRadius) {
		speed = 0.0f;
	}
	//Inbetween outer radius and inner radius
	else if (distance > innerRadius) {
		speed = maxSpeed * sqrtf(((distance - innerRadius) / (outerRadius - innerRadius)));
	}
	else if (distance <= innerRadius) {
		speed = -maxSpeed * sqrtf((1.0f - (distance / innerRadius)));
	}
	velocity.x += ((speed * direction.x) - velocity.x) * inertiaFactor;
	velocity.y += ((speed * direction.y) - velocity.y) * inertiaFactor;

	enemy->SetVelocity(velocity);
}

//Run away Behavior
RunAwayBehavior::RunAwayBehavior(float speed, AbstractEnemy* self) : Behavior(0, 0, self) {
	this->speed = speed;
}

void RunAwayBehavior::BehaviorAction() {
	//Go Away the target
	Vector2 velocity = -(targetFunc() - enemy->m_vPos);
	velocity.Normalize();
	enemy->SetVelocity(velocity * speed);
}

//Shoot Behavior
ShootBehavior::ShootBehavior(float period, float delay, float speed, float damage, AbstractEnemy* self, projectileTypes type) : Behavior(period, delay, self) {
	this->projectileSpeed = speed;
	projDamage = damage;
	projType = type;
}

void ShootBehavior::BehaviorAction() {
	//yeah
}

void ShootBehavior::GetProjectile(std::function<projectileTypes()> projFunc) {
	this->projFunc = projFunc;
}

//Default linear shoot (just goes toward target)
LinearShoot::LinearShoot(float period, float delay, float speed, float damage, AbstractEnemy* self, projectileTypes type) : ShootBehavior(period, delay, speed, damage, self, type) {

}

void LinearShoot::BehaviorAction() {
	Vector2 velocity = targetFunc() - enemy->m_vPos;
	velocity.Normalize();
	Projectile* proj = m_pObjectManager->spawnProjectile(projType, enemy->m_vPos, enemy, velocity * projectileSpeed, projDamage);
}


//Radiates from all directions from entity
RadialShoot::RadialShoot(float period, float delay, float speed, float damage, int numShots, int offset, AbstractEnemy* self, projectileTypes type) : ShootBehavior(period, delay, speed, damage, self, type) {
	this->numShots = numShots;
	startOffset = offset;
}

void RadialShoot::BehaviorAction() {
	//Suffer.
	float degreeBetween = 360.0 / numShots;
	float degs = startOffset;
	Vector2 velocity;
	for (int i = 0; i < numShots; i++) {
		float rads = XMConvertToRadians(degs + (degreeBetween * i));

		Vector2 velocity = Vector2(cosf(rads), sinf(rads));
		velocity.Normalize();

		Projectile* proj = m_pObjectManager->spawnProjectile(projType, enemy->m_vPos, enemy, velocity * projectileSpeed, projDamage);
	}
}

//Shoots at target for number of shots spread around the spread
ShotgunShoot::ShotgunShoot(float period, float delay, float speed, float damage, int numShots, float spread, AbstractEnemy* self, projectileTypes type) : ShootBehavior(period, delay, speed, damage, self, type) {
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
		//Get the radians of the current 
		float rads = XMConvertToRadians(startDeg + (degGap * i));

		Vector2 velocity = Vector2(cosf(rads), sinf(rads));
		velocity.Normalize();

		Projectile* proj = m_pObjectManager->spawnProjectile(projType, enemy->m_vPos, enemy, velocity * projectileSpeed, projDamage);
	}
}
SpiralShoot::SpiralShoot(float period, float delay, float speed, float damage, AbstractEnemy* self, projectileTypes type, float angleIncrement)
	: ShootBehavior(period, delay, speed, damage, self, type), angleIncrement(angleIncrement), currentAngle(0) {
}
void SpiralShoot::BehaviorAction() {
	if (totalAngle >= 360.0f) {
		// Reset the angle and total angle to start a new spiral
		currentAngle = 0;
		totalAngle = 0;
		return;
	}
	float rads = XMConvertToRadians(currentAngle);
	Vector2 velocity = Vector2(cosf(rads), sinf(rads));
	velocity.Normalize();
	Projectile* proj = m_pObjectManager->spawnProjectile(projType, enemy->m_vPos, enemy, velocity * projectileSpeed, projDamage);
	currentAngle += angleIncrement;
}