/// \file Game.h
/// \brief Interface for the game class CGame.

#ifndef __L4RC_GAME_GAME_H__
#define __L4RC_GAME_GAME_H__

#include "Component.h"
#include "Settings.h"
#include "Common.h"
#include "ObjectManager.h"
#include "UIManager.h"
#include "Renderer.h"

/// \brief The game class.
///
/// The game class is the object-oriented implementation of the game. This class
/// must contain the following public member functions. `Initialize()` does
/// initialization and will be run exactly once at the start of the game.
/// `ProcessFrame()` will be called once per frame to create and render the
/// next animation frame. `Release()` will be called at game exit but before
/// any destructors are run.

class CGame: 
  public LComponent, 
  public LWindow,
  public CCommon{ 
  float volumeLevel;

  private:
    void BeginGame(); ///< Begin playing the game.
    void KeyboardHandler(); ///< The keyboard handler.
    void RenderFrame(); ///< Render an animation frame.
    void DisplayPos();
    void DisplayScrap();
    void FollowCamera(); ///< Make camera follow player character.
    
    Vector3* cameraVelocity;    ///<Just a value to update the camera velocity
    void RenderMenu();
    GameState m_eGameState = GameState::Menu;
    GameState m_ePreviousGameState; // To track the state before entering tutorial
    int m_nCurrentTutorialPage; // To track the current tutorial page
    int m_nCurrentCreditPage = 0;

  public:
    ~CGame(); ///< Destructor.
    void RenderGameOver();
    void RenderPause();
    void RenderVictory();
    void RenderCredits();
    void LoadSounds(); ///< Load sounds.
    void Initialize(); ///< Initialize the game.
    void ProcessFrame(); ///< Process an animation frame.
    void Release(); ///< Release the renderer.

    void RenderTutorial();
    //GameState m_eGameState; ///< Current game state.

}; //CGame

#endif //__L4RC_GAME_GAME_H__
