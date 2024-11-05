/// \file ObjectManager.h
/// \brief Interface for the object manager CObjectManager.

#pragma once

#include <list>

#include "Component.h"
#include "Common.h"
#include "Settings.h"
#include "BaseObjectManager.h"
#include "Player.h"
#include "AbstractEnemy.h"
#include "Projectile.h"
#include "TestEnemy.h"
#include "MachineGunner.h"
#include "CurrencyDrop.h"
#include "SniperE.h"
#include "DynamicCircle.h"

using namespace std;

/// \brief The object manager.
///
/// A collection of all of the game objects.

class CObjectManager :
    public LComponent,
    public CCommon,
    public LBaseObjectManager<CObject>,
    public LSettings {

private:
    vector<CShape*> m_stdShapes[NUM_MOTIONTYPES];   ///< Array of the list of motion types (like dynamic, kinematic, etc)
    list<CObject*> m_stdObjectList; ///< Object list.
    vector<AbstractEnemy*> m_enemyList; ///< Enemy list.

    CShape* MakeShape(CShapeDesc* sd, eSprite sprite);  ///< Makes a shape

    //Collision and detection responses
    void BroadPhase();
    bool NarrowPhase(CShape* pShape, CDynamicCircle* pCirc);

public:
    CObjectManager(); ///< Constructor.
    ~CObjectManager(); ///< Destructor.

    CObject* create(eGameObjects, Vector2&); ///< Creates a new object
    CObject* createPickup(eGameObjects, Vector2&); ///< Creates a new pickup object

    //Projectile functions
    Projectile* createProjectile(eGameObjects, Vector2&, CObject*);
    Projectile* spawnProjectile(projectileTypes type, Vector2& pos, CObject* spawner);

    //Deletes all dead things
    void CullDeadObjects();

    void clear(); ///< Reset to initial conditions.
    void move(); ///< Move all objects.
    void draw(); ///< Draw all objects.
    void addEnemy(AbstractEnemy*);    ///< Add an enemy to the enemy list(to get referenced later)
    CShape* AddShape(CShape*); ///< Adds shapew to the list.

    //Functions to get enemies
    AbstractEnemy* getRandomEnemy();  ///< Get a random enemy from the enemy list
    AbstractEnemy* getRandomEnemy(Vector2, float);   ///<Gets a random enemy in a certain range to a point
    vector<AbstractEnemy*> getEnemiesInRange(Vector2, float);   ///<Gets all enemies in a certain range to a point
}; //CObjectManager