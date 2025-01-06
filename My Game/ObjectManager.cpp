/// \file ObjectManager.cpp
/// \brief Code for the object manager class CObjectManager.

#include "ObjectManager.h"
#include <iterator>
#include "ComponentIncludes.h"
#include "WaveController.h"
#include "TileManager.h"
#include "box2d/box2d.h"
#include "RoomManager.h"
#include "Room.h"
#include "BigBattery.h"
#include "HealthUp.h"
#include "HealingPot.h"
#include "DamageUp.h"
#include "Goop.h"
#include "ExplosiveBarrel.h"
#include "RenewableBattery.h"
#include "SpeedUp.h"
#include "ParticleManager.h"
#include "Roach.h"
#include "BasicRat.h"
#include "Bird.h"
#include "Particle.h"
#include "ParticleEngine.h"
#include "BossTeleporter.h"
#include "ExplosiveFrog.h"
#include "TubeBoss.h"
#include "Dog.h"
#include "DogCage.h"
#include "EnergyPot.h"
#include "FireRate.h"
#include "Shop.h"
#include "Shotgun.h"
#include "Sniper.h"
#include "PelletGun.h"
#include "BurstRifle.h"
#include "BetterRifle.h"
#include "RocketLauncher.h"
#include "RapidRifle.h"

CObjectManager::CObjectManager() {

} //constructor

CObjectManager::~CObjectManager() {
    for (auto const& p : m_stdObjectList) //for each object
        delete p; //delete objects

    for (auto const& p : m_decalList) {
        delete p;
    }

} //destructor

void CObjectManager::clearObjects() {
    //Kill every object
    for (auto const& obj : m_stdObjectList) {
        //But don't kill the player or the dog (that would be bad and sad)
        if (obj == m_pPlayer) continue;
        if (obj == m_pDog) continue;
        obj->kill();
    }

    //Set changed = true for later
    changed = true;
}

CObject* CObjectManager::create(eGameObjects t, Vector2& v) {
    CObject* obj = nullptr;
    switch (t) {
        case eGameObjects::Player:
            obj = new Player(v);
            obj->createShape();
            break;
        case eGameObjects::Projectile:
            obj = new Projectile(10, 175, v, Vector2(0, 0), projectileTypes::Basic);
            break;
        case eGameObjects::SnakeEnemy:
            obj = new TestEnemy(v);
            obj->createShape();
            break;
       case eGameObjects::MachineGunner:
            obj = new MachineGun(v);
            obj->createShape();
            break;
        case eGameObjects::SniperEnemy:
            obj = new SniperE(v);
            obj->createShape();
            break;
        case eGameObjects::Rat_Boss:
            obj = new RatBoss(v);
            obj->createShape();
            currBoss = (AbstractBoss*)obj;
            break;
        case eGameObjects::Scrap:
            obj = new CurrencyDrop(v);
            break;
		case eGameObjects::Battery:
			obj = new BatteryDrop(v);
            break;
        case eGameObjects::Goop:
            obj = new Goop(v);
            obj->createShape();
            break;
        case eGameObjects::ExplosiveBarrel:
            obj = new ExplosiveBarrel(v);
            obj->createShape();
            break;
        case eGameObjects::Roach:
            obj = new Roach(v);
            obj->createShape();
            break;
        case eGameObjects::Rat:
            obj = new BasicRat(v);
            obj->createShape();
            break;
        case eGameObjects::RadFrog:
            obj = new ExplosiveFrog(v);
            obj->createShape();
            break;
        case eGameObjects::Bird:
            obj = new Bird(v);
            obj->createShape();
            break;
        case eGameObjects::TubeBoss:
            obj = new TubeBoss(v);
            obj->createShape();
            currBoss = (AbstractBoss*)obj;
            break;
        case eGameObjects::BossTeleporter:
            obj = new BossTeleporter(v);
            break;
        case eGameObjects::FloorTeleporter:
            obj = new BossTeleporter(v);
            static_cast<BossTeleporter*>(obj)->isBoss = false;
            break;
        case eGameObjects::Dog:
            obj = new Dog(v);
            obj->createShape();
            m_pDog = static_cast<Dog*>(obj);
            break;
        case eGameObjects::Cage:
            obj = new DogCage(v);
            obj->createShape();
            break;
       /* case eGameObjects::Chest:
            obj = new Chest(v);
            break;*/
        default:
            break;
    }
    m_stdObjectList.push_back(obj);
    return obj;
}

CObject* CObjectManager::createPickup(eGameObjects t, Vector2& v) {
    CObject* obj = nullptr;
    AbstractWeapon* gun = nullptr;
    switch (t) {
    case eGameObjects::Scrap:
        obj = new CurrencyDrop(v);
        break;
	case eGameObjects::Battery:
		obj = new BatteryDrop(v);
		break;
    case eGameObjects::Chest:
        obj = new Chest(v);
        break;
    case eGameObjects::Bigbattery:
        obj = new BigBattery(v);
        break;
    case eGameObjects::RenewableBattery:
        obj = new RenewableBattery(v);
        break;
    case eGameObjects::HealthUp:
        obj = new HealthUp(v);
        break;
    case eGameObjects::HealingPot:
        obj = new HealthPot(v);
        break;
    case eGameObjects::FullHeal:
        obj = new HealthPot(v);
        dynamic_cast<HealthPot*>(obj)->SetHealAmount(20000);
        break;
    case eGameObjects::DamageUp:
        obj = new DamageUpgrade(v);
        break;
    case eGameObjects::SpeedUp:
        obj = new SpeedUp(v);
        break;
	case eGameObjects::EnergyPotion:
		obj = new EnergyPot(v);
		break;
    case eGameObjects::FireRateUp:
        obj = new FireRateUpgrade(v);
        break;
    case eGameObjects::Shop:
        obj = new Shop(v);
        break;

    case eGameObjects::Shotgun:
        gun = new Shotgun(m_pPlayer->m_vPos);
        m_pPlayer->EquipWeapon(gun);
        return gun;
    case eGameObjects::Sniper:
        gun = new Sniper(m_pPlayer->m_vPos);
        m_pPlayer->EquipWeapon(gun);
        return gun;
    case eGameObjects::PelletGun:
        gun = new PelletGun(m_pPlayer->m_vPos);
        m_pPlayer->EquipWeapon(gun);
        return gun;
    case eGameObjects::BurstRifle:
        gun = new BurstRifle(m_pPlayer->m_vPos);
        m_pPlayer->EquipWeapon(gun);
        return gun;
    case eGameObjects::BetterRifle:
        gun = new BetterRifle(m_pPlayer->m_vPos);
        m_pPlayer->EquipWeapon(gun);
        return gun;
    case eGameObjects::MachineGun:
        gun = new RapidRifle(m_pPlayer->m_vPos);
        m_pPlayer->EquipWeapon(gun);
        return gun;
    case eGameObjects::RocketLauncher:
        gun = new RocketLauncher(m_pPlayer->m_vPos);
        m_pPlayer->EquipWeapon(gun);
        return gun;

    default:
        break;
    }
    m_stdObjectList.push_back(obj);
    return obj;
}

CObject* CObjectManager::createDecal(float lifeTime, Vector2& pos, eSprite type) {
    CObject* obj;
    switch(type) {
        case eSprite::Splat:
            obj = new Decal(lifeTime, type, pos);
            obj->m_nCurrentFrame = m_pRandom->randn(0, 2);
            break;
        case eSprite::Destroyed_tube:
            obj = new Decal(lifeTime, type, pos);
            break;
    }

    m_decalList.push_back(obj);
    return obj;
}

//Creates a projectile by finding which type it maps to and spawning it
Projectile* CObjectManager::spawnProjectile(projectileTypes t, Vector2& v, CObject* source, Vector2& velocity, float damage) {
    Projectile* proj = nullptr;
    switch (t) {
        case projectileTypes::Basic:
            proj = (Projectile*) create(eGameObjects::Projectile, v);
            proj->m_f4Tint = source->team == SNAKE ? proj->m_f4Tint : XMFLOAT4(Colors::Orange);
            break;
        case projectileTypes::Green:
            proj = (Projectile*)create(eGameObjects::Projectile, v);
            proj->m_nSpriteIndex = (UINT)eSprite::Mucus;
            proj->m_fXScale = 1.25f;
            proj->m_fYScale = 1.25f;
            /*
            proj->particleEmitter = [&](Projectile* proj) {
                if (proj->emitTime + .1f < m_pTimer->GetTime()) {
                    //Have it emit
                    float randf = m_pRandom->randf(); //random number from 0.0 to 1.0
                    float randomOffset = m_pRandom->randf(); //random number from 0.0 to 1.0
                    float radians = atan2(-proj->m_direction.y, -proj->m_direction.x);
                    randomOffset *= PI / 3.0;   //random number from 0.0 to PI/2
                    randomOffset -= PI / 6.0;   //random number from -PI/4 to PI/4
                    proj->emitTime = m_pTimer->GetTime();

                    LParticleDesc2D d;
                    d.m_nSpriteIndex = (UINT)eSprite::Splat_fragment;
                    d.m_nCurrentFrame = m_pRandom->randn(0, 2);
                    d.m_vPos = proj->m_vPos;
                    d.m_fLifeSpan = .65f;
                    d.m_fMaxScale = 1.5f;
                    d.m_fScaleInFrac = 0.15f;
                    d.m_fFadeOutFrac = 0.6f;
                    Vector2 direction = Vector2(cosf(radians + randomOffset), sinf(radians + randomOffset));
                    direction.Normalize();
                    d.m_vVel = direction * (150.0 + 100.0 * randf);
                    d.m_vAccel = -direction * 2;
                    //d.m_fRoll = radians + randomOffset - PI / 4.0;
                    m_pParticleEngine->create(d); //create particle
                    
                }
                   
                };
                */
            break;
        case projectileTypes::Piercing:
            proj = (Projectile*)create(eGameObjects::Projectile, v);
            proj->isPiercing = true;
            proj->m_f4Tint = source->team == SNAKE ? proj->m_f4Tint : XMFLOAT4(Colors::DarkOrange);
            break;
        case projectileTypes::BigPiercing:
            proj = (Projectile*)create(eGameObjects::Projectile, v);
            proj->isPiercing = true;
            proj->m_fXScale = 2;
            proj->m_fYScale = 2;
            proj->m_f4Tint = source->team == SNAKE ? proj->m_f4Tint : XMFLOAT4(Colors::DarkRed);
            break;
        case projectileTypes::KindaBig:
            proj = (Projectile*)create(eGameObjects::Projectile, v);
            proj->isPiercing = true;
            proj->m_fXScale = 1.5f;
            proj->m_fYScale = 1.5f;
            proj->m_f4Tint = source->team == SNAKE ? proj->m_f4Tint : XMFLOAT4(Colors::Red);
            break;
        case projectileTypes::Big:
            proj = (Projectile*)create(eGameObjects::Projectile, v);
            proj->m_fXScale = 2;
            proj->m_fYScale = 2;
            proj->m_f4Tint = source->team == SNAKE ? proj->m_f4Tint : XMFLOAT4(Colors::DarkRed);
            break;
        case projectileTypes::KindaBigNonPiercing:
            proj = (Projectile*)create(eGameObjects::Projectile, v);
            proj->m_fXScale = 1.5f;
            proj->m_fYScale = 1.5f;
            proj->m_f4Tint = source->team == SNAKE ? proj->m_f4Tint : XMFLOAT4(Colors::Red);
            break;
        case projectileTypes::TubeRadial:
            proj = (Projectile*)create(eGameObjects::Projectile, v);
            proj->m_f4Tint = XMFLOAT4(Colors::Red);
            proj->m_fXScale = 1.25f;
            proj->m_fYScale = 1.25f;
            proj->maxLife = 10.0f;
            break;
        case projectileTypes::Small:
            proj = (Projectile*)create(eGameObjects::Projectile, v);
            proj->m_fXScale = .75f;
            proj->m_fYScale = .75f;
            break;
        case projectileTypes::Blue:
            proj = (Projectile*)create(eGameObjects::Projectile, v);
            proj->m_nSpriteIndex = (UINT)eSprite::BlueShot;
            break;
        case projectileTypes::Feather:
            proj = (Projectile*)create(eGameObjects::Projectile, v);
            proj->m_nSpriteIndex = (UINT)eSprite::Feather;
            break;
        case projectileTypes::Rocket:
            proj = (Projectile*)create(eGameObjects::Projectile, v);
            proj->m_nSpriteIndex = (UINT)eSprite::Rocket;
            proj->m_fXScale = 1.25f;
            proj->m_fYScale = 1.25f;
            proj->addHitEffect([&](CObject* obj, Vector2 pos) {
                //Get all entities in range
                vector<LivingEntity*> entitiesInRange = getLivingEntitiesInRange(pos, 150);
                m_pAudio->play(eSound::Explosion, Vector2::Zero, .5f);
                m_pParticleManager->PlayExplosion(pos, 150);
                //Damage them
                for (LivingEntity* entity : entitiesInRange) {
                    //Deal some amount of damage to every entity
                    entity->takeDamage(20);
                }
                });
            break;
        default:
            proj = (Projectile*)create(eGameObjects::Projectile, v);
    }
    proj->team = source->team;
    proj->m_damage = damage;
    float velocityAdditive = 0;
    if (dynamic_cast<Player*>(source) != nullptr) {
        Vector2 pos = (*m_mousePos) - source->m_vPos;
        pos.Normalize();
        Vector2 normalizedSource = source->GetVelocity();
        normalizedSource.Normalize();
        velocityAdditive = normalizedSource.Dot(pos);
        velocityAdditive = std::fmax(.1, velocityAdditive);
    }
    
    proj->SetVelocity(velocity + (source->GetVelocity() * velocityAdditive * .5f));
    proj->createShape();
    return proj;
}


void CObjectManager::CullDeadObjects() {   

    //Loop throug the object list and get rid of dead objects
    for (auto i = m_decalList.begin(); i != m_decalList.end();) {
        if ((*i)->isDead()) {
            if ((*i)->shapeCreated) {
                b2DestroyBody((*i)->bodyId);
            }

            delete* i; //delete object

            //And finally delete the poiner
            i = m_decalList.erase(i);
        } //if

        else ++i; //advance to next object
    } //for

    //Loop throug the object list and get rid of dead objects
    for (auto i = m_stdObjectList.begin(); i != m_stdObjectList.end();) {
        if ((*i)->isDead()) {
            if ((*i)->shapeCreated) {
                b2DestroyBody((*i)->bodyId);
            }

            if (*i == currBoss) currBoss = nullptr;           ///<We want to check if the boss dies also

            delete* i; //delete object

            //Also remove it from the enemy list (we need to stop having so many lists)
            auto itEnemy = std::find(m_enemyList.begin(), m_enemyList.end(), *i);
            if (itEnemy != m_enemyList.end()) {
                m_enemyList.erase(itEnemy);

                if (currBoss != nullptr) {
                    currBoss->onMinionDeath();     ///<Sometimes the boss also wants to know when something dies
                }
                else {
                    m_pWaveController->enemyDeath();
                }
            }

            //And finally delete the poiner
            i = m_stdObjectList.erase(i);
        } //if

        else ++i; //advance to next object
    } //for

} //CullDeadObjects

//Destroys all terrain shapes
void CObjectManager::clearTerrain() {
    for (Hallway* hall : m_pRoomManager->GetAllHallways()) {
        for (b2ShapeId& body : hall->getShapes()) {
            b2DestroyShape(body, false);
        }
    }

    for (Room* room : m_pRoomManager->GetAllRooms()) {
        for (b2BodyId& body : room->wallIds) {
            b2DestroyBody(body);
        }
    }

    if (isBoss) {
        m_pRoomManager->finalizeBoss();
    }
    else {
        m_pRoomManager->finalizeFloor();
    }
    

    changed = false;
}

void CObjectManager::clear() {

    // Delete all objects
    for (auto const& p : m_stdObjectList)
        delete p; 

    // Clear both the main object list and the enemy list
    m_stdObjectList.clear(); 
    m_enemyList.clear();

    // Reset any other necessary game state elements
    // For example, if you have a wave controller, you might want to reset it
    if (m_pWaveController) {
        m_pWaveController->Reset(); // Assuming you add a Reset method to WaveController
    }
} //clear

void CObjectManager::draw() {
    //Draw hallways
    for (Hallway* hallway : m_pRoomManager->GetAllHallways()) {
        if (hallway == m_pRoomManager->activePath) {
            continue;
        }
        hallway->Draw();
    }
    if (m_pRoomManager->activePath != nullptr) {
        m_pRoomManager->activePath->Draw();
    }
    

    for (Room* room : m_pRoomManager->GetAllRooms()) {
        room->Draw(eSprite::Tile);
    }
    
    //Draw decals under the objects
    for (auto const& p : m_decalList) {
        m_pRenderer->Draw((LSpriteDesc2D*)p);
    }

    for (auto const& p : m_stdObjectList) //for each object
        if (p->m_nSpriteIndex != static_cast<UINT>(eSprite::NoSprite)) //if it has a sprite
            m_pRenderer->Draw((LSpriteDesc2D*)p); //draw it
} //Draw

void CObjectManager::move() {
    //Move all of the objects (yippe)

    //Draw decals under the objects
    for (auto const& p : m_decalList) {
        p->move();
    }

    //Call move on all objects first to get changes in velocity and the like
    for (auto const& p : m_stdObjectList) {
        p->move();
    }

    //Check to see if the room changed
    for (Room* room : m_pRoomManager->GetAllRooms()) {
        //Check room collision bounds
        if (room->GetDirectXBounds().Intersects(m_pPlayer->getBounds()) && room != m_pRoomManager->GetCurrentRoom()) {
            m_pRoomManager->SetCurrentRoom(room);
        }
    }
    

    //loop through all collision events from box2d
    b2SensorEvents sensorEvents = b2World_GetSensorEvents(worldId);
    for (int i = 0; i < sensorEvents.beginCount; i++) {
        b2SensorBeginTouchEvent* beginTouch = sensorEvents.beginEvents + i;
        CObject* objA = static_cast<CObject*>(b2Body_GetUserData(b2Shape_GetBody(beginTouch->sensorShapeId)));
        CObject* objB = static_cast<CObject*>(b2Body_GetUserData(b2Shape_GetBody(beginTouch->visitorShapeId)));

        if (objA != nullptr)
            objA->CollisionResponse(objB);

        if (objB != nullptr)
            objB->CollisionResponse(objA);
    }

    //Also test for objects touching
    b2ContactEvents contactEvents = b2World_GetContactEvents(worldId);

    //Loop through every contact event
    for (int i = 0; i < contactEvents.beginCount; ++i)
    {
        b2ContactBeginTouchEvent* beginEvent = contactEvents.beginEvents + i;

        CObject* objA = static_cast<CObject*>(b2Body_GetUserData(b2Shape_GetBody(beginEvent->shapeIdA)));
        CObject* objB = static_cast<CObject*>(b2Body_GetUserData(b2Shape_GetBody(beginEvent->shapeIdB)));

        if (objA != nullptr) {
            objA->CollisionResponse(objB);
        }

        if (objB != nullptr) {
            objB->CollisionResponse(objA);
        }
    }

    //Clear dead objects after broad phases
    CullDeadObjects();

    //Also be silly and destroy walls and hallways
    if (changed) {
        clearTerrain();
    }

} //move

void CObjectManager::addEnemy(AbstractEnemy* enemy) {
    m_enemyList.push_back(enemy);
} //Adds enemy to the enemy list



AbstractEnemy* CObjectManager::getRandomEnemy() {
    if (m_enemyList.size() == 0) {
        return nullptr;
    }
    int rand = m_pRandom->randn(0, m_enemyList.size() - 1);
    AbstractEnemy* temp = m_enemyList.at(rand);
    return temp;
} //Gets a random enemy from the enemy list

AbstractEnemy* CObjectManager::getRandomEnemy(Vector2 pos, float range) {
    if (m_enemyList.size() == 0) {
        return nullptr;
    }
    vector<AbstractEnemy*> tempList = getEnemiesInRange(pos, range);
    return tempList.at(m_pRandom->randn(0, m_enemyList.size() - 1));
} //Gets a random enemy in a certain range from the enemy list

vector<AbstractEnemy*> CObjectManager::getEnemiesInRange(Vector2 pos, float range) {
    vector<AbstractEnemy*> temp;
    for (auto i = m_enemyList.begin(); i != m_enemyList.end(); i++) {
        if ((*i)->m_vPos.Distance((*i)->m_vPos, pos) < range) {
            temp.push_back(*i);
        } //if the distance is good
    }
    return temp;
} //Gets all enemies in a certain range from a point from the enemy list


AbstractEnemy* CObjectManager::getClosestEnemy(Vector2 pos) {
    if (m_enemyList.size() == 0) {
        return nullptr;
    }

    AbstractEnemy* temp = nullptr;
    float distance = std::numeric_limits<float>::max();

    for (auto i = m_enemyList.begin(); i != m_enemyList.end(); i++) {
        AbstractEnemy* curr = (*i);
        float currDistance = curr->m_vPos.Distance(curr->m_vPos, pos);
        if (currDistance < distance) {
            distance = currDistance;
            temp = curr;
        } //If the distance is closer to the distance
    }
    return temp;
} //Gets the closest enemy to a point


//Gets all living entities within a certain range
vector<LivingEntity*> CObjectManager::getLivingEntitiesInRange(Vector2 pos, float range) {
    vector<LivingEntity*> temp;
    for (auto i = m_stdObjectList.begin(); i != m_stdObjectList.end(); i++) {
        LivingEntity* le = dynamic_cast<LivingEntity*>((*i));
        if (le == nullptr) {
            continue;
        }
        if (le->m_vPos.Distance(le->m_vPos, pos) < range && !le->isDead()) {
            temp.push_back(le);
        } //if the distance is good
    }
    return temp;
}

//Gets all living entities within a certain range
vector<LivingEntity*> CObjectManager::getLivingEntitiesInRange(CObject* obj, float range) {
    vector<LivingEntity*> temp;
    for (auto i = m_stdObjectList.begin(); i != m_stdObjectList.end(); i++) {
        if ((*i)->isDead()) {
            continue;
        }
        LivingEntity* le = dynamic_cast<LivingEntity*>((*i));
        if (le == nullptr) {
            continue;
        }
        if (le->m_vPos.Distance(le->m_vPos, obj->m_vPos) < range) {
            temp.push_back(le);
        } //if the distance is good
    }
    return temp;
}

//Gets the floors teleporter
CObject* CObjectManager::getTeleporter() {
    for (auto i = m_stdObjectList.begin(); i != m_stdObjectList.end(); i++) {
        if ((*i)->isDead()) {
            continue;
        }
        BossTeleporter* te = dynamic_cast<BossTeleporter*>((*i));
        if (te == nullptr) {
            continue;
        }
        return *i;
    }
}

