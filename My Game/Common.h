/// \file Common.h
/// \brief Interface for the class CCommon.

#pragma once

#include "GameDefines.h"
#include "box2d/box2d.h"

#define PI 3.141592653589793f

//forward declarations to make the compiler less stroppy

class CObjectManager;
class LParticleEngine2D;
class UIManager;
class CRenderer;
class Player;
class Dog;
class WaveController;
class LParticleEngine2D;
class CTileManager;
class RoomManager;
class ParticleManager;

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

class CCommon{
protected:
    static CRenderer* m_pRenderer; ///< Pointer to the renderer.
    static CObjectManager* m_pObjectManager; ///< Pointer to the object manager.
    static UIManager* m_pUIManager;
    static Player* m_pPlayer; ///< Pointer to the player.
    static Dog* m_pDog; ///< Pointer to the dog (may get populated).
    static Vector2* m_mousePos;
    static int* m_scrapAmt;
    static int* m_waveNumber;
    static WaveController* m_pWaveController;
    static Vector2 m_vWorldSize; ///< World height and width.
    static LParticleEngine2D* m_pParticleEngine; ///< Pointer to particle engine.
    static CTileManager* m_pTileManager; ///< Pointer to tile manager. 
    static RoomManager* m_pRoomManager;
    static ParticleManager* m_pParticleManager;

    static b2WorldId worldId;
    static GameState* m_pGameState; 

public:
    static float GetRadians(Vector2, Vector2);   ///< This function returns the angle of the second vector using the first vector as the origin
    static float GetDegrees(Vector2, Vector2);   ///< This function returns the angle of the second vector using the first vector as the origin in degrees
    static float GetRadiansBetween(Vector2, Vector2);   ///< This function returns the angle from the first vector to the second. note that this angle is signed so order matters
    static Vector2 RotateVector(Vector2, float);    ///< This function returns the input vector rotated around its origin by the specified amount of radians
    static float MeasureTextWidth(const wchar_t* text);
    static Vector3 SmoothDamp(Vector3 currPos, Vector3 targetPos, Vector3& velocity, float smoothTime, float deltaTime, float maxSpeed = FLT_MAX);
    static float EaseInOut(float t);
    template <typename T> T GetRandomElement(const std::vector<T>& vec);    ///< Gets a random element from a vector
    static float lerp(float a, float b, float t);
    static void SetGameState(GameState state) { if (m_pGameState) *m_pGameState = state; }
    static GameState GetGameState() { return m_pGameState ? *m_pGameState : GameState::Playing; }
    static void InitGameState(GameState* pGameState) { m_pGameState = pGameState; }
    static Vector2 toVector(b2Vec2 vec);
}; //CCommon