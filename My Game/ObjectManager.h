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
#include "box2d/box2d.h"
#include "BatteryDrop.h"
#include "Chest.h"
#include "RatBoss.h"
#include "AbstractBoss.h"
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
    list<CObject*> m_stdObjectList; ///< Object list.
    list<CObject*> m_decalList;     ///<The list of decals
    vector<AbstractEnemy*> m_enemyList; ///< Enemy list.

    bool changed = false;
    
public:
    CObjectManager(); ///< Constructor.
    ~CObjectManager(); ///< Destructor.

    void clearObjects();    ///<Clears all physics objects and everything but the player...
    void clearTerrain();

    bool isBoss = true;
    AbstractBoss* currBoss = nullptr;     ///<Sometimes we want a pointer to the current boss. So here it is

    CObject* create(eGameObjects, Vector2&); ///< Creates a new object
    CObject* createPickup(eGameObjects, Vector2&); ///< Creates a new pickup object
    CObject* createDecal(float, Vector2&, eSprite);

    int getEnemyListSize() { return m_enemyList.size(); }

    //Projectile functions
    Projectile* spawnProjectile(projectileTypes type, Vector2& pos, CObject* spawner, Vector2& velocity, float damage);

    //Deletes all dead things
    void CullDeadObjects();

    void clear(); ///< Reset to initial conditions.
    void move(); ///< Move all objects.
    void draw(); ///< Draw all objects.
    void addEnemy(AbstractEnemy*);    ///< Add an enemy to the enemy list(to get referenced later)


    //Functions to get enemies
    AbstractEnemy* getRandomEnemy();  ///< Get a random enemy from the enemy list
    AbstractEnemy* getRandomEnemy(Vector2, float);   ///<Gets a random enemy in a certain range to a point
    AbstractEnemy* getClosestEnemy(Vector2);        ///<Gets the closest enemy to a certain position
    vector<AbstractEnemy*> getEnemiesInRange(Vector2, float);   ///<Gets all enemies in a certain range to a point
    vector<LivingEntity*> getLivingEntitiesInRange(Vector2, float); ///<Gets all living entities in a certain range to a point :3
    vector<LivingEntity*> getLivingEntitiesInRange(CObject*, float); ///<Gets all living entities in a certain range to a point :3

    CObject* getTeleporter();
}; //CObjectManager