/// \file Game.cpp
/// \brief Code for the game class CGame.

#include "Game.h"

#include "GameDefines.h"
#include "ComponentIncludes.h"

#include "shellapi.h"

/// Delete the sprite descriptor. The renderer needs to be deleted before this
/// destructor runs so it will be done elsewhere.

CGame::~CGame(){
  delete m_pRenderer;
  delete m_pObjectManager;
} //destructor

/// Create the renderer and the sprite descriptor load images and sounds, and
/// begin the game.

void CGame::Initialize(){
  m_pRenderer = new CRenderer; 
  m_pRenderer->Initialize(eSprite::Size); 
  m_pRenderer->LoadImages(); //load images from xml file list

  m_mousePos = new Vector2(0, 0);
  m_scrapAmt = new int;
  *m_scrapAmt = 0;

  m_pObjectManager = new CObjectManager;

  BeginGame();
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

  if (m_pKeyboard->TriggerDown('K'))
      m_pPlayer->addSegment(new DefaultTurret(m_pPlayer->m_vPos));

  if (m_pKeyboard->TriggerDown('B')) {
      FireRateComponent* fireRate = new FireRateComponent(m_pPlayer->m_vPos);
      m_pPlayer->addSegment(fireRate);
      fireRate->onPlace();
  }

  if (m_pKeyboard->TriggerDown('E'))
      m_pObjectManager->create(eGameObjects::Enemy1, Vector2(m_pRandom->randn(0, m_nWinWidth), m_pRandom->randn(0, m_nWinHeight)));

  if(m_pKeyboard->TriggerDown(VK_BACK)) //restart game
    BeginGame(); //restart game
} //KeyboardHandler

/// Draw the game objects. The renderer is notified of the start and end of the
/// frame so that it can let Direct3D do its pipelining jiggery-pokery.

void CGame::DisplayPos() {
    const std::string s = std::to_string(m_mousePos->x) + " " + std::to_string(m_mousePos->y); //frame rate
    m_pRenderer->DrawScreenText(s.c_str(), m_vWinCenter); //draw to screen
}

void CGame::DisplayScrap() {
    //Create the wide string we want to display
    if (m_scrapAmt == nullptr) {
        return;
    }
    std::wstring wideString = L"Scrap: " + std::to_wstring(*m_scrapAmt);
    //get how wide it'd be if we displayed it
    float width = m_pRenderer->MeasureTextWidth(wideString.c_str());
    //calculate padding from the right hand side of the screen
    float topPadding = 30;   ///<Just some arbitrary number for how far from the tp[ it should be
    float rightPadding = (m_nWinWidth - width) - 40;    ///<Get how far from the right side to start displaying. And some other arbitrary padding
    m_pRenderer->DrawScreenText(wideString.c_str(), Vector2(rightPadding, topPadding)); //draw to screen
}


void CGame::RenderFrame(){
  m_pRenderer->BeginFrame(); //required before rendering
  
  m_pObjectManager->draw(); //draw all objects
  DisplayScrap();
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
  m_pAudio->BeginFrame(); //notify audio player that frame has begun

  m_pTimer->Tick([&](){ //all time-dependent function calls should go here
      m_pObjectManager->move();
  });

  RenderFrame(); //render a frame of animation
} //ProcessFrame