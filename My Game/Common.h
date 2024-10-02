/// \file Common.h
/// \brief Interface for the class CCommon.

#pragma once

#include "GameDefines.h"

#define PI 3.141592653589793

//forward declarations to make the compiler less stroppy

class CObjectManager;
class CRenderer;
class Player;

/// \brief The common variables class.
///
/// CCommon is a singleton class that encapsulates 
/// things that are common to different game components,
/// including game state variables.
/// Making it a singleton class means
/// that we can avoid passing its member variables
/// around as parameters, which makes the code
/// minisculely faster, and more importantly, reduces
/// function clutter.

class CCommon {
protected:
    static CRenderer* m_pRenderer; ///< Pointer to the renderer.
    static CObjectManager* m_pObjectManager; ///< Pointer to the object manager.
    static Player* m_pPlayer; ///< Pointer to the player.
    static Vector2* m_mousePos;

public:
    static float GetDegrees(Vector2, Vector2);   ///< This function returns the degrees between two points
}; //CCommon