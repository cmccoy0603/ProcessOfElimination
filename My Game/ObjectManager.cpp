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
        default:
            break;
    }
    m_stdObjectList.push_back(obj);
    return obj;
}

void CObjectManager::CullDeadObjects() {
    for (auto i = m_stdObjectList.begin(); i != m_stdObjectList.end();) {
        if ((*i)->isDead()) {
            delete* i; //delete object
            i = m_stdObjectList.erase(i); //remove from object list and advance to next object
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