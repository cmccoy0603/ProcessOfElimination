/// \file Game.cpp
/// \brief Code for the game class CGame.

#include "Game.h"

#include "GameDefines.h"
#include "ComponentIncludes.h"

#include "shellapi.h"
#include "WaveController.h"
/// Delete the sprite descriptor. The renderer needs to be deleted before this
/// destructor runs so it will be done elsewhere.

CGame::~CGame(){
  delete m_pRenderer;
  delete m_pObjectManager;
  delete m_pUIManager;
} //destructor

/// Create the renderer and the sprite descriptor load images and sounds, and
/// begin the game.

void CGame::Initialize(){
  m_pRenderer = new CRenderer; 
  m_pRenderer->Initialize(eSprite::Size); 
  m_pRenderer->LoadImages(); //load images from xml file list

  

  //Draw the background image for window
  //m_pRenderer->Draw(eSprite::Main_menu_image, Vector2(m_nWinWidth / 2, m_nWinHeight / 2));


  m_mousePos = new Vector2(0, 0);
  m_scrapAmt = new int;
  *m_scrapAmt = 0;

  m_pObjectManager = new CObjectManager;
  m_pUIManager = new UIManager;
  m_pWaveController = new WaveController;

  m_eGameState = GameState::Menu; // Initialize game state to Menu
} //Initialize

/// Release all of the DirectX12 objects by deleting the renderer.

void CGame::Release(){
  delete m_pRenderer;
  m_pRenderer = nullptr; //for safety
} //Release

/// Call this function to start a new game. This should be re-entrant so that
/// you can restart a new game without having to shut down and restart the
/// program.

void CGame::BeginGame(){  
  m_pObjectManager->clear();

  m_pObjectManager->create(eGameObjects::HeadComp , m_vWinCenter);

} //BeginGame

/// Poll the keyboard state and respond to the key presses that happened since
/// the last frame.

void CGame::KeyboardHandler(){
  m_pKeyboard->GetState(); //get current keyboard state 

  //Update the mouse position
  POINT pt;
  GetCursorPos(&pt);
  ScreenToClient(m_Hwnd, &pt);

  m_mousePos->x = pt.x;
  m_mousePos->y = m_nWinHeight - pt.y;

  if (m_pKeyboard->TriggerDown(VK_SPACE))
      m_pPlayer->addSegment();

  //Handle buying stuff. This should be called done elsewhere after milestone 1
  if (m_pKeyboard->TriggerDown('1')) {
      //Buy basic turret
      //see if the player has enough money to buy whatever
      if (*m_scrapAmt >= 20) {
          //See if there is an empty spot
          if (m_pPlayer->replaceSegment(new DefaultTurret(m_pPlayer->m_vPos))) {
              *m_scrapAmt -= 20;
          }
          else {
              printf("No empty segments");
          }
      }
      else {
          printf("Not enough money");
      }
  }

  //Handle buying stuff. This should be called done elsewhere after milestone 1
  if (m_pKeyboard->TriggerDown('2')) {
      //Buy fireRate
      //see if the player has enough money to buy whatever
      if (*m_scrapAmt >= 30) {
          FireRateComponent* fireRate = new FireRateComponent(m_pPlayer->m_vPos);
          //See if there is an empty spot
          if (m_pPlayer->replaceSegment(fireRate)) {
              *m_scrapAmt -= 30;
              fireRate->onPlace();
          }
          else {
              printf("No empty segments");
          }
      }
      else {
          printf("Not enough money");
      }
  }

  //Handle buying stuff. This should be called done elsewhere after milestone 1
  if (m_pKeyboard->TriggerDown('3')) {
      //Buy shotgun turret
      //see if the player has enough money to buy whatever
      if (*m_scrapAmt >= 25) {
          //See if there is an empty spot
          if (m_pPlayer->replaceSegment(new ShotgunTurret(m_pPlayer->m_vPos))) {
              *m_scrapAmt -= 25;
          }
          else {
              printf("No empty segments");
          }
      }
      else {
          printf("Not enough money");
      }
  }

  //Handle buying stuff. This should be called done elsewhere after milestone 1
  if (m_pKeyboard->TriggerDown('4')) {
      //Buy sniper turret
      //see if the player has enough money to buy whatever
      if (*m_scrapAmt >= 40) {
          //See if there is an empty spot
          //TODO: Replace this with a sniper turret
          if (m_pPlayer->replaceSegment(new SniperTurret(m_pPlayer->m_vPos))) {
              *m_scrapAmt -= 40;
          }
          else {
              printf("No empty segments");
          }
      }
      else {
          printf("Not enough money");
      }
  }



  if (m_pKeyboard->TriggerDown('K'))
      m_pPlayer->addSegment();  //new DefaultTurret(m_pPlayer->m_vPos)

  if (m_pKeyboard->TriggerDown('B')) {
      FireRateComponent* fireRate = new FireRateComponent(m_pPlayer->m_vPos);
      m_pPlayer->addSegment(fireRate);
      fireRate->onPlace();
  }

  if (m_pKeyboard->TriggerDown('E'))
      m_pWaveController->spawnEnemies();

  if (m_pKeyboard->TriggerDown('L'))
      m_pObjectManager->create(eGameObjects::MachineGunner, Vector2(m_pRandom->randn(0, m_nWinWidth), m_pRandom->randn(0, m_nWinHeight)));
      
  if (m_pKeyboard->TriggerDown('R'))    
       m_pObjectManager->create(eGameObjects::Enemy2, Vector2(m_pRandom->randn(0, m_nWinWidth), m_pRandom->randn(0, m_nWinHeight)));

  if (m_pKeyboard->TriggerDown('M'))
      *m_scrapAmt += 20;

  if(m_pKeyboard->TriggerDown(VK_BACK)) //restart game
    BeginGame(); //restart game
} //KeyboardHandler

/// Draw the game objects. The renderer is notified of the start and end of the
/// frame so that it can let Direct3D do its pipelining jiggery-pokery.

void CGame::DisplayPos() {
    const std::string s = std::to_string(m_mousePos->x) + " " + std::to_string(m_mousePos->y); //frame rate
    m_pRenderer->DrawScreenText(s.c_str(), m_vWinCenter); //draw to screen
}


void CGame::RenderMenu() {
    m_pRenderer->BeginFrame(); // Required before rendering

    // Draw the main menu background image
    m_pRenderer->Draw(eSprite::Main_menu_image, Vector2(m_nWinWidth / 2, m_nWinHeight / 2));

    // Display menu title
    const std::wstring title = L"King Mecha-Cobra";
    m_pRenderer->DrawScreenTextScaled(title.c_str(), Vector2(m_nWinWidth / 2 - 250, m_nWinHeight / 4), 2, Colors::Gold);

    // Display play button instructions
    const std::wstring playText = L"Press Enter to Play";
    m_pRenderer->DrawScreenText(playText.c_str(), Vector2(m_nWinWidth / 2 - 150, m_nWinHeight / 2));

    m_pRenderer->EndFrame(); // Required after rendering
}




void CGame::RenderFrame(){
  m_pRenderer->BeginFrame(); //required before rendering
  
  //Draw the background image for window
  m_pRenderer->Draw(eSprite::Background_image, Vector2(m_nWinWidth / 2, m_nWinHeight / 2));

  m_pObjectManager->draw(); //draw all objects
  m_pUIManager->draw();
  //DisplayPos();


  m_pRenderer->EndFrame(); //required after rendering
} //RenderFrame

/// This function will be called regularly to process and render a frame
/// of animation, which involves the following. Handle keyboard input.
/// Notify the  audio player at the start of each frame so that it can prevent
/// multiple copies of a sound from starting on the same frame.  
/// Move the game objects. Render a frame of animation.

void CGame::ProcessFrame(){
  KeyboardHandler(); //handle keyboard input

  if (m_eGameState == GameState::Menu) {
      RenderMenu(); // Render the main menu
      if (m_pKeyboard->TriggerDown(VK_RETURN)) { // Start game on 'Enter'
          m_eGameState = GameState::Playing;
          BeginGame(); // Start a new game
      }
  }
  else if (m_eGameState == GameState::Playing) {
      m_pAudio->BeginFrame(); // Notify audio player that frame has begun

      m_pTimer->Tick([&]() { // <--- all the time-dependent function calls should go here
          m_pObjectManager->move();
          m_pWaveController->move();
          });

      RenderFrame(); // Render a frame of animation
  }
} //ProcessFrame