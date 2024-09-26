/// \file ObjectManager.cpp
/// \brief Code for the object manager class CObjectManager.

#include "ObjectManager.h"

#include "ComponentIncludes.h"

CObjectManager::CObjectManager() {
} //constructor

CObjectManager::~CObjectManager() {
    for (auto const& p : m_stdObjectList) //for each object
        delete p; //delete object
} //destructor

void CObjectManager::create(eGameObjects t, Vector2& v) {
    switch (t) {
    case eGameObjects::Player:
        Player* b = new Player(v);
        m_stdObjectList.push_back(b);
    }
}

void CObjectManager::clear() {
    for (auto const& p : m_stdObjectList) //for each object
        delete p; //delete object

    m_stdObjectList.clear(); //clear the object list
} //clear

void CObjectManager::draw() {
    for (auto const& p : m_stdObjectList) { //for each object
        m_pRenderer->Draw(p);
    } //for
} //Draw

void CObjectManager::move() {
    for (auto const& p : m_stdObjectList) //for each object
        p->move();
} //move