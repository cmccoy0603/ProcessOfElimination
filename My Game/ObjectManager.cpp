/// \file ObjectManager.cpp
/// \brief Code for the object manager class CObjectManager.

#include "ObjectManager.h"

#include "ComponentIncludes.h"
#include "DefaultHead.h"

CObjectManager::CObjectManager() {
} //constructor

CObjectManager::~CObjectManager() {
    for (auto const& p : m_stdObjectList) //for each object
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
    default:
        break;
    }
    m_stdObjectList.push_back(obj);
    return obj;
}

void CObjectManager::CullDeadObjects() {
    //Loop throug the object list and get rid of dead objects
    for (auto i = m_stdObjectList.begin(); i != m_stdObjectList.end();) {
        if ((*i)->isDead()) {
            delete* i; //delete object
            i = m_stdObjectList.erase(i); //remove from object list and advance to next object
        } //if

        else ++i; //advance to next object
    } //for

    //Also remove from the enemy list if they're dead
    for (auto i = m_enemyList.begin(); i != m_enemyList.end();) {
        if ((*i)->isDead()) {
            delete* i; //delete object
            i = m_enemyList.erase(i); //remove from object list and advance to next object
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
    for (auto const& p : m_stdObjectList) { //for each object
        p->draw();
    } //for
} //Draw

void CObjectManager::move() {
    for (auto const& p : m_stdObjectList) //for each object
        p->move();
    CullDeadObjects();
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

void CObjectManager::calculateHitboxSizes() {
    for (auto const& p : m_stdObjectList) { //for each object
        Vector2 hitboxSize = p->getHitboxSize();
        // You can store or use the hitboxSize as needed
    } //for
} //calculateHitboxSizes