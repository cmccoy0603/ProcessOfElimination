/// \file ObjectManager.cpp
/// \brief Code for the object manager class CObjectManager.

#include "ObjectManager.h"
#include <iterator>
#include "ComponentIncludes.h"
#include "DefaultHead.h"
#include "WaveController.h"
#include "TileManager.h"

CObjectManager::CObjectManager() {
} //constructor

CObjectManager::~CObjectManager() {
    for (auto const& p : m_stdObjectList) //for each object
        delete p; //delete object
    for (auto const& p : m_collisionList) //for each object
        delete p; //delete object
} //destructor

CObject* CObjectManager::create(eGameObjects t, Vector2& v) {
    CObject* obj = nullptr;
    switch (t) {
        case eGameObjects::Player:
            obj = new Player(v);
            break;
        case eGameObjects::HeadComp:
            obj = new DefaultHead(v);
            break;
        case eGameObjects::Projectile:
            obj = new Projectile(10, 175, v, Vector2(0, 0), projectileTypes::Basic);
            break;
        case eGameObjects::Enemy1:
            obj = new TestEnemy(v);
            break;
       case eGameObjects::MachineGunner:
         obj = new MachineGun(v);
           break;
        case eGameObjects::Enemy2:
            obj = new SniperE(v);
            break;
        case eGameObjects::Scrap:
            obj = new CurrencyDrop(v);
            break;
		case eGameObjects::Battery:
			obj = new BatteryDrop(v);
            break;
        case eGameObjects::Chest:
            obj = new Chest(v);
            break;
        default:
            break;
    }
    m_stdObjectList.push_back(obj);
    addCollisionObject(obj);
    return obj;
}

CObject* CObjectManager::createPickup(eGameObjects t, Vector2& v) {
    CObject* obj = nullptr;
    switch (t) {
    case eGameObjects::Scrap:
        obj = new CurrencyDrop(v);
        break;
	case eGameObjects::Battery:
		obj = new BatteryDrop(v);
		break;
    default:
        break;
    }
    m_stdObjectList.push_back(obj);
    return obj;
}


//Creates a projectile by calling the create function and assigns its team
Projectile* CObjectManager::createProjectile(eGameObjects t, Vector2& v, CObject* source) {
    CObject* obj = create(t, v);
    Projectile* proj = dynamic_cast<Projectile*>(obj);
    proj->team = source->team;
    return proj;
}

//Creates a projectile by finding which type it maps to and spawning it
Projectile* CObjectManager::spawnProjectile(projectileTypes t, Vector2& v, CObject* source) {
    Projectile* proj = nullptr;
    switch (t) {
        case projectileTypes::Basic:
            //TODO: Find some way to have 
            proj = new Projectile(10, 175, v, Vector2(0, 0), projectileTypes::Basic);
            break;
    }
    proj->team = source->team;
    m_stdObjectList.push_back(proj);
    addCollisionObject(proj);
    return proj;
}

void CObjectManager::addCollisionObject(CObject* obj) {
    m_collisionList.push_back(obj);
}


void CObjectManager::CullDeadObjects() {
    //Loop throug the object list and get rid of dead objects
    for (auto i = m_stdObjectList.begin(); i != m_stdObjectList.end();) {
        if ((*i)->isDead()) {
            delete* i; //delete object

            //Remove it from the collision list aswell as the obj list
            auto itCollision = std::find(m_collisionList.begin(), m_collisionList.end(), *i);
            if (itCollision != m_collisionList.end()) {
                m_collisionList.erase(itCollision);
            }

            //Also remove it from the enemy list (we need to stop having so many lists)
            auto itEnemy = std::find(m_enemyList.begin(), m_enemyList.end(), *i);
            if (itEnemy != m_enemyList.end()) {
                m_enemyList.erase(itEnemy);
                m_pWaveController->enemyDeath();
            }

            //And finally delete the poiner
            i = m_stdObjectList.erase(i);
        } //if

        else ++i; //advance to next object
    } //for

    //Loop through the collision list and get rid of dead objects (anything that we missed the first pass)
    for (auto i = m_collisionList.begin(); i != m_collisionList.end();) {
        if ((*i)->isDead()) {
            delete* i; //delete object
            i = m_collisionList.erase(i); //remove from object list and advance to next object
        } //if

        else ++i; //advance to next object
    } //for

} //CullDeadObjects

void CObjectManager::clear() {
    for (auto const& p : m_stdObjectList) //for each object
        delete p; //delete object

    m_stdObjectList.clear(); //clear the object list
} //clear

void CObjectManager::draw() {
    m_pTileManager->Draw(eSprite::Tile);
    for (auto const& p : m_stdObjectList) { //for each object
        p->draw();
    } //for
    m_pTileManager->DrawBoundingBoxes(eSprite::GreenLine);
} //Draw

void CObjectManager::move() {
    CullDeadObjects();
    for (auto const& p : m_stdObjectList) //for each object
        p->move();
	BroadPhase();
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

void CObjectManager::BroadPhase() {
    for (std::list<CObject*>::iterator i = m_collisionList.begin(); i != m_collisionList.end(); i++) {
        for (std::list<CObject*>::iterator j = i; (++j) != m_collisionList.end();) {
            narrowPhase(*i, *j);
        }
    }

    //Check wall collisions
    for (CObject* pObj : m_stdObjectList) {
        if (pObj->isDead()) {
            continue;
        }
        //Can collide with two walls at the same time (presumably)
        for(int i = 0; i < 2; i++) {
            Vector2 norm;
            float d = 0;
            //Check the collision
            if (m_pTileManager->CollideWithWall(pObj->m_Aabb, norm, d)) {
                pObj->CollisionResponse(norm, d); //respond 
            }
        }
        
    } //for

} //BroadPhase

void CObjectManager::narrowPhase(CObject* obj1, CObject* obj2) {
    if (obj1->collisionActive && obj2->collisionActive) {

        if (obj1->m_Aabb.Intersects(obj2->m_Aabb)) {
            Vector2 collisionNormal = obj1->m_vPos - obj2->m_vPos;
            collisionNormal.Normalize();
            obj1->CollisionResponse(obj2->m_Aabb, collisionNormal, obj2);
            obj2->CollisionResponse(obj1->m_Aabb, -collisionNormal, obj1);
        }

    }
}//Narrow Phase
