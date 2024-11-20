/// \file ObjectManager.cpp
/// \brief Code for the object manager class CObjectManager.

#include "ObjectManager.h"
#include <iterator>
#include "ComponentIncludes.h"
#include "WaveController.h"
#include "TileManager.h"
#include <Contact.h>
#include <Shape.h>
#include "RoomManager.h"
#include "Room.h"

#include "BigBattery.h"
CObjectManager::CObjectManager() {
} //constructor

CObjectManager::~CObjectManager() {
    for (auto const& p : m_stdObjectList) //for each object
        delete p; //delete objects

    //Delete all shapes of motion type
    for (eMotionType m = STATIC; m <= DYNAMIC; m = eMotionType(m + 1))
        for (auto const& p : m_stdShapes[m])
            delete p;
} //destructor

CObject* CObjectManager::create(eGameObjects t, Vector2& v) {
    CObject* obj = nullptr;
    switch (t) {
        case eGameObjects::Player:
            obj = new Player(v);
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
       /* case eGameObjects::Chest:
            obj = new Chest(v);
            break;*/
        default:
            break;
    }
    //Make the shape (this way this can overpass wacky constructor calling heirarchy)
    obj->createShape();
    //Set the objects shape to point to the object
    obj->GetShape()->SetUserPtr(obj);
    m_stdObjectList.push_back(obj);
    AddShape(obj->GetShape());
    return obj;
}

//Have this be in a objects constructor?
CShape* CObjectManager::MakeShape(CShapeDesc* sd) {
    CShape* p = nullptr;

    //Switch between the different motion types to make the write Shape
    switch(sd->m_eMotionType) {
        case KINEMATIC:
            switch (sd->m_eShapeType) {
            case POINT_SHAPE:   p = new CKinematicPoint(*(CPointDesc*)sd); break;
            case LINESEG_SHAPE: p = new CKinematicLineSeg(*(CLineSegDesc*)sd); break;
            case CIRCLE_SHAPE:  p = new CKinematicCircle(*(CCircleDesc*)sd); break;
            case ARC_SHAPE:     p = new CKinematicArc(*(CArcDesc*)sd); break;
            } //switch 
            break;

        case STATIC:
            switch (sd->m_eShapeType) {
            case POINT_SHAPE:   p = new CPoint(*(CPointDesc*)sd); break;
            case LINESEG_SHAPE: p = new CLineSeg(*(CLineSegDesc*)sd); break;
            case CIRCLE_SHAPE:  p = new CCircle(*(CCircleDesc*)sd); break;
            case ARC_SHAPE:     p = new CArc(*(CArcDesc*)sd); break;
            } //switch
            break;

        case DYNAMIC:
            p = new CDynamicCircle(*(CDynamicCircleDesc*)sd);
            break;
    } //switch

    return p;
}

CShape* CObjectManager::AddShape(CShape* p) {
    switch (p->GetMotionType()) {
    case STATIC:
        m_stdShapes[STATIC].push_back(p);
        break;

    case KINEMATIC:
        m_stdShapes[KINEMATIC].push_back(p);
        break;

    case DYNAMIC:
        m_stdShapes[DYNAMIC].push_back(p);
        break;
    } //switch

    return p;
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
    case eGameObjects::Chest:
        obj = new Chest(v);
        break;
    case eGameObjects::Bigbattery:
        obj = new BigBattery(v);
        break;
    default:
        break;
    }
    m_stdObjectList.push_back(obj);
    return obj;
}

//Creates a projectile by finding which type it maps to and spawning it
Projectile* CObjectManager::spawnProjectile(projectileTypes t, Vector2& v, CObject* source, Vector2& velocity, float damage) {
    Projectile* proj = nullptr;
    switch (t) {
        case projectileTypes::Basic:
            proj = (Projectile*) create(eGameObjects::Projectile, v);
            break;
    }
    proj->team = source->team;
    proj->m_damage = damage;
    proj->SetVelocity(velocity);
    return proj;
}


void CObjectManager::CullDeadObjects() {
    //Clear the shapes first
    //Loop through each shape list
    for (eMotionType m = STATIC; m <= DYNAMIC; m = eMotionType(m + 1))
        //Loop through each shape
        for (auto i = m_stdShapes[m].begin(); i != m_stdShapes[m].end();) {
            CObject* object = (CObject*)(*i)->GetUserPtr();
            if (object->isDead()) {
                delete *i;
                i = m_stdShapes[m].erase(i);
            }
            else {
                ++i;
            }
        }
            

    //Loop throug the object list and get rid of dead objects
    for (auto i = m_stdObjectList.begin(); i != m_stdObjectList.end();) {
        if ((*i)->isDead()) {
            delete* i; //delete object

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

} //CullDeadObjects

void CObjectManager::clear() {
    for (auto const& p : m_stdObjectList) //for each object
        delete p; //delete object

    m_stdObjectList.clear(); //clear the object list
} //clear

void CObjectManager::draw() {
    m_pTileManager->Draw(eSprite::Tile);

    for (auto const& p : m_stdObjectList) //for each object
        if (p->m_nSpriteIndex != static_cast<UINT>(eSprite::NoSprite)) //if it has a sprite
            m_pRenderer->Draw((LSpriteDesc2D*)p); //draw it

    m_pRoomManager->GetCurrentRoom()->DrawBoundingBoxes();
} //Draw

void CObjectManager::move() {
    //Move all of the objects (yippe)

    //Call move on all objects first to get changes in velocity and the like
    for (auto const& p : m_stdObjectList)
        p->move();

    //Now adjust positions using the CShape move function
    for (int j = 0; j < m_nMIterations; j++) {
        for (auto const& p : m_stdShapes[KINEMATIC])
            p->move();

        auto i = m_stdShapes[DYNAMIC].begin();
        while (i != m_stdShapes[DYNAMIC].end()) {
            (*i)->move(); //move it

            ++i;
        } //while

        for (int i = 0; i < m_nCIterations; i++)
            BroadPhase(); //broadphase collision detection and response
    } //for

    //Clear dead objects after broad phases
    CullDeadObjects();

    //Update each game object with its position
    for (auto const& p : m_stdObjectList)
        p->Update();

    Room* newRoom;
    std::vector<Room*> rooms = m_pRoomManager->GetAllRooms();

    //Check to see what room the player is in
    for (auto i = rooms.begin(); i != rooms.end(); i++) {
        //Check to see if they collide
        if (m_pPlayer->GetAABB() && (*i)->GetRoomBounds()) {
            //Update which room the player is in
            newRoom = (*i);
            //Check to see if the player was just already in that room
            if (newRoom != m_pRoomManager->GetCurrentRoom()) {
                //If not update the room in the room manager and do the new stuff
                m_pRoomManager->SetCurrentRoom(newRoom);
                break;
            }
        }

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

//Do collisions for dynamic shapes with everything else
void CObjectManager::BroadPhase() {
    const auto begin = m_stdShapes[DYNAMIC].begin();
    const auto end = m_stdShapes[DYNAMIC].end();

    //Do it 4 times for whatever reason
    for (int k = 0; k < 4; k++)
        for (auto i = begin; i != end; i++) {
            const auto pCirc = (CDynamicCircle*)*i; //pointer to current dynamic shape

            //Check for collisions with all static shapes
            for (auto const& pShape : m_stdShapes[STATIC]) //static shapes
                NarrowPhase(pShape, pCirc);

            //Check collisions with all walls in the current room the players in
            for (auto const& wall : m_pRoomManager->GetCurrentRoom()->GetRoomWalls()) {
                NarrowPhase(wall, pCirc);
            }

            //Now all kinematic shapoes
            for (auto const& pShape : m_stdShapes[KINEMATIC]) //kinematic shapes
                NarrowPhase(pShape, pCirc);
            //Now other dynamic shapes
            for (auto j = next(i); j != end; j++) //dynamic shapes, later numbered to avoid doubling up
                NarrowPhase(*j, pCirc);
        } //for

} //BroadPhase

bool CObjectManager::NarrowPhase(CShape* pShape, CDynamicCircle* pCirc) {
    bool bHit = false;

    CContactDesc cd(pShape, pCirc);

    //See if theres a collision
    if (pShape->PreCollide(cd)) {
        //Sensors don't do anything on collision (hence the name)
        if (!pShape->GetSensor()) {
            pCirc->PostCollide(cd);
        }
            

        bHit = true;
        CObject* pObj0 = (CObject*)(pCirc->GetUserPtr());
        CObject* pObj1 = (CObject*)(pShape->GetUserPtr());

        pObj0->CollisionResponse(pObj1);
        pObj1->CollisionResponse(pObj0);
    } //if

    return bHit;
}//Narrow Phase
