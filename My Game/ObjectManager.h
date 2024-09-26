/// \file ObjectManager.h
/// \brief Interface for the object manager CObjectManager.

#pragma once

#include <list>

#include "Player.h"

#include "Component.h"
#include "Common.h"
#include "Settings.h"

using namespace std;

/// \brief The object manager.
///
/// A collection of all of the game objects.

class CObjectManager :
    public LComponent,
    public CCommon,
    public LSettings {

private:
    list<CObject*> m_stdObjectList; ///< Object list.

public:
    CObjectManager(); ///< Constructor.
    ~CObjectManager(); ///< Destructor.

    void create(eGameObjects, Vector2&); ///< Creates a new object

    void clear(); ///< Reset to initial conditions.
    void move(); ///< Move all objects.
    void draw(); ///< Draw all objects.
}; //CObjectManager