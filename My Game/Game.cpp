/// \file Game.cpp
/// \brief Code for the game class CGame.

#include "Game.h"

#include "GameDefines.h"
#include "ComponentIncludes.h"
#include "ParticleEngine.h"
#include "TileManager.h"
#include "RoomManager.h"
#include "ParticleManager.h"

#include "shellapi.h"
#include "WaveController.h"
#include "AudioManager.h"

using namespace std;

/// Delete the sprite descriptor. The renderer needs to be deleted before this
/// destructor runs so it will be done elsewhere.

CGame::~CGame(){
  delete m_pRenderer;
  delete m_pObjectManager;
  delete m_pUIManager;
  delete m_pParticleEngine;
  delete m_pTileManager;
  delete m_pRoomManager;
  delete m_pParticleManager;
  b2DestroyWorld(worldId);
} //destructor

/// Create the renderer and the sprite descriptor load images and sounds, and
/// begin the game.

void CGame::Initialize(){
  m_pRenderer = new CRenderer; 
  m_pRenderer->Initialize(eSprite::Size); 
  m_pRenderer->LoadImages(); //load images from xml file list


  // Start playing background music when the game starts
  //

  m_pParticleEngine = new LParticleEngine2D(m_pRenderer);
  m_pTileManager = new CTileManager((size_t)m_pRenderer->GetWidth(eSprite::Tile));
  m_pRoomManager = new RoomManager((size_t)m_pRenderer->GetWidth(eSprite::Tile));

  //Draw the background image for window
  //m_pRenderer->Draw(eSprite::Main_menu_image, Vector2(m_nWinWidth / 2, m_nWinHeight / 2));

  m_mousePos = new Vector2(0, 0);
  m_scrapAmt = new int;
  *m_scrapAmt = 0;
  cameraVelocity = new Vector3(0.0f, 0.0f, 0.0f);

  LoadSounds();

  m_pObjectManager = new CObjectManager;
  m_pUIManager = new UIManager;
  m_pWaveController = new WaveController;
  m_pParticleManager = new ParticleManager;

  m_eGameState = GameState::Menu;
  CCommon::InitGameState(&m_eGameState); // Initialize the static pointer

  volumeLevel = 0.3f; // Default to 30%
  m_ePreviousGameState = GameState::Menu;
  m_nCurrentTutorialPage = 1;
  //m_eGameState = GameState::Menu; // Initialize game state to Menu
  //m_pGameState = &m_eGameState; // Set the pointer in CCommon

} //Initialize

void CGame::LoadSounds() {
    m_pAudio->Initialize(eSound::Size);

    m_pAudio->Load(eSound::Damage, "Damage");
    m_pAudio->Load(eSound::Shoot, "Shoot");
    m_pAudio->Load(eSound::Dash, "Dash");

    m_pAudio->Load(eSound::Background_music, "Background_music");
    m_pAudio->Load(eSound::Redshift, "Redshift");
    m_pAudio->Load(eSound::Blueshift, "Blueshift");
    //m_pAudio->Load(eSound::Necromancer, "Necromancer");

    m_pAudio->Load(eSound::Burst, "Burst");
    m_pAudio->Load(eSound::Explosion, "Explosion");
    m_pAudio->Load(eSound::RoomClear, "Room_clear");
    m_pAudio->Load(eSound::Block, "Block");
    m_pAudio->Load(eSound::Crash, "Crash");
    m_pAudio->Load(eSound::Door_close, "Door_close");

    //Dog
    m_pAudio->Load(eSound::DogBark0, "Dog_bark0");
    m_pAudio->Load(eSound::DogBark1, "Dog_bark1");
    m_pAudio->Load(eSound::DogBark2, "Dog_bark2");
    m_pAudio->Load(eSound::DogGroan, "Dog_groan");
    m_pAudio->Load(eSound::DogGrowl, "Dog_growl");
    m_pAudio->Load(eSound::DogWhine, "Dog_whine");
} //LoadSounds

/// Release all of the DirectX12 objects by deleting the renderer.

void CGame::Release(){
  delete m_pRenderer;
  m_pRenderer = nullptr; //for safety
} //Release

/// Call this function to start a new game. This should be re-entrant so that
/// you can restart a new game without having to shut down and restart the
/// program.

void CGame::BeginGame(){
    m_pParticleEngine->clear();

    b2WorldDef worldDef = b2DefaultWorldDef();
    //any changes to the world parameters go here
    worldDef.maximumLinearSpeed = 9999.0;
    worldId = b2CreateWorld(&worldDef);   //initalize box2d physics

  m_pObjectManager->clear();

  m_pParticleEngine->clear();

  m_pRoomManager->clear();
  
  m_pWaveController->clear();

  m_pRoomManager->currFloor = 1;

  //Chug away and calculate the first floor
  m_pRoomManager->GenerateFloor();

  m_pObjectManager->create(eGameObjects::Player, m_pRoomManager->GetCurrentRoom()->centerPos);

  m_pDog = nullptr;

  m_pAudio->loop(eSound::Background_music);

  *m_scrapAmt = 0;

} //BeginGame

/// Poll the keyboard state and respond to the key presses that happened since
/// the last frame.

void CGame::KeyboardHandler(){
  m_pKeyboard->GetState(); //get current keyboard state 

  //Update the mouse position
  POINT pt;
  GetCursorPos(&pt);
  ScreenToClient(m_Hwnd, &pt);

  //Get the bottom left of the screen in new coordinates
  Vector2 bottomLeft(m_pRenderer->GetCameraPos().x - m_vWinCenter.x, m_pRenderer->GetCameraPos().y - m_vWinCenter.y);

  m_mousePos->x = bottomLeft.x + pt.x;
  m_mousePos->y = bottomLeft.y + (m_nWinHeight - pt.y);

  /*
  if (m_pKeyboard->TriggerDown('L'))
      m_pObjectManager->create(eGameObjects::MachineGunner, Vector2(m_pRandom->randn(0, m_nWinWidth), m_pRandom->randn(0, m_nWinHeight)));
      
  if (m_pKeyboard->TriggerDown('R'))    
       m_pObjectManager->create(eGameObjects::SniperEnemy, Vector2(m_pRandom->randn(0, m_nWinWidth), m_pRandom->randn(0, m_nWinHeight)));

  if (m_pKeyboard->TriggerDown('B'))
      m_pObjectManager->create(eGameObjects::Rat_Boss, *(m_pRoomManager->GetCurrentRoom()->getFloorPos()));

  if (m_pKeyboard->TriggerDown('C'))
      m_pObjectManager->createPickup(eGameObjects::Chest, *m_mousePos);

  if (m_pKeyboard->TriggerDown('M'))
      m_pObjectManager->createPickup(eGameObjects::Shop, *m_mousePos);
      
  if (m_pKeyboard->TriggerDown('T'))
      m_pObjectManager->create(eGameObjects::Cage, *m_mousePos);
      */
  /*
  if (m_pKeyboard->TriggerDown('B')) {
      m_pPlayer->buff();
      m_pPlayer->Teleport(m_pObjectManager->getTeleporter()->m_vPos);
  }


  if (m_pKeyboard->TriggerDown('H')) {
      m_pRoomManager->currFloor = 2;
      m_pRoomManager->startBoss();
      m_pPlayer->buff();
  }

  if (m_pKeyboard->TriggerDown('M'))
      *m_scrapAmt += 20;

   */
      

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
    m_pRenderer->BeginFrame();

    // Draw the main menu background image
    m_pRenderer->Draw(eSprite::Main_menu_image, Vector2(m_nWinWidth / 2, m_nWinHeight / 2));



    // Display menu title
    const std::wstring title1 = L"Process of Elimination";
    m_pRenderer->DrawScreenTextScaled(title1.c_str(), Vector2(m_nWinWidth / 2 - 247, m_nWinHeight / 4 + 2), 2, Colors::Black);

    // Display menu title
    const std::wstring title = L"Process of Elimination";
    m_pRenderer->DrawScreenTextScaled(title.c_str(), Vector2(m_nWinWidth / 2 - 250, m_nWinHeight / 4), 2, Colors::Gold);

    // Display play button instructions
    const std::wstring playText = L"Press Enter to Play";
    m_pRenderer->DrawScreenTextScaled(playText.c_str(), Vector2(m_nWinWidth / 2 - 150, m_nWinHeight / 2), 1, Colors::White);

    // Add tutorial button instructions
    const std::wstring tutorialText = L"Press T for Tutorial";
    m_pRenderer->DrawScreenTextScaled(tutorialText.c_str(), Vector2(m_nWinWidth / 2 - 150, m_nWinHeight / 2 + 50), 1, Colors::White);

    const std::wstring creditText = L"Press C for Credits";
    m_pRenderer->DrawScreenTextScaled(creditText.c_str(), Vector2(m_nWinWidth / 2 - 150, m_nWinHeight / 2 + 100), 1, Colors::White);

    m_pRenderer->EndFrame();
}

void CGame::RenderCredits() {
    m_pRenderer->BeginFrame();

    // Draw the main menu background image
    m_pRenderer->Draw(eSprite::Background_image, Vector2(m_pRenderer->GetCameraPos()));



    //Display menu title
    const std::wstring title1 = L"Credits";
    m_pRenderer->DrawScreenTextScaled(title1.c_str(), Vector2(m_nWinWidth / 2 - 247, m_nWinHeight / 4 + 2), 2, Colors::Black);

    //Display menu title
    const std::wstring title = L"Credits";
    m_pRenderer->DrawScreenTextScaled(title.c_str(), Vector2(m_nWinWidth / 2 - 250, m_nWinHeight / 4), 2, Colors::Gold);

    //All of the wstrings to be printed to screen
    const std::wstring playText = L"Programmers";
    const std::wstring programmers = L"Aydan\nCamden\nChristian\nFrederick";
    const std::wstring art = L"Additional Art";
    const std::wstring artists = L"Frederick\nZoe\n";
    const std::wstring sound = L"Sound and Music";
    const std::wstring soundCredits = L"DerekTheDank\nDanijel Zambo\nJanet Lalla-Hamblin\nSadiquecat\nJoel Gerlach\n";

    switch (m_nCurrentCreditPage) {
        case 0:
            //The credits for the programmers (us!) and the artists (Frederick and my girlfriend)
            m_pRenderer->DrawScreenTextScaled(playText.c_str(), Vector2(m_nWinWidth / 2 - 247, m_nWinHeight / 2 - 75), 1.5, Colors::White);

            m_pRenderer->DrawScreenTextScaled(programmers.c_str(), Vector2(m_nWinWidth / 2 - 247, m_nWinHeight / 2 - 15), .75, Colors::White);

            m_pRenderer->DrawScreenTextScaled(art.c_str(), Vector2(m_nWinWidth / 2 - 247, m_nWinHeight / 2 + 125), 1.5, Colors::White);

            m_pRenderer->DrawScreenTextScaled(artists.c_str(), Vector2(m_nWinWidth / 2 - 247, m_nWinHeight / 2 + 185), .75, Colors::White);
            break;
        case 1:
            //The credits for the sounds! Made by my friends and by people and free sounds.com. Oh and generated by some online tool
            m_pRenderer->DrawScreenTextScaled(sound.c_str(), Vector2(m_nWinWidth / 2 - 247, m_nWinHeight / 2 - 75), 1.5, Colors::White);

            m_pRenderer->DrawScreenTextScaled(soundCredits.c_str(), Vector2(m_nWinWidth / 2 - 247, m_nWinHeight / 2 - 15), .75, Colors::White);
            break;
    }

    //Also render navigation instructions (thank you Frederick)
    const std::wstring navText = L"Left/Right Arrow to Navigate | ESC to Exit";
    m_pRenderer->DrawScreenTextScaled(
        navText.c_str(),
        Vector2(m_nWinWidth / 2 - 250, m_nWinHeight - 50),
        0.75f,
        Colors::White
    );

    m_pRenderer->EndFrame();
}

void CGame::RenderGameOver() {
    m_pRenderer->BeginFrame();

    // Draw a white background
    //m_pRenderer->Draw(eSprite::Death_Image, Vector2(m_nWinWidth / 2, m_nWinHeight / 2));

    // Display "Game Over" text
    
    //const std::wstring gameOverText = L"Game Over";
    //m_pRenderer->DrawScreenTextScaled(gameOverText.c_str(),
    //    Vector2(m_nWinWidth / 2 - 150, m_nWinHeight / 3),
    //    2.0f,
    //    Colors::Black);

    const std::wstring title = L"Game Over";
    m_pRenderer->DrawScreenTextScaled(title.c_str(), Vector2(m_nWinWidth / 2 - 250, m_nWinHeight / 4), 3, Colors::Black);

    // Display restart instruction
    const std::wstring restartText = L"Press Enter to Restart";
    m_pRenderer->DrawScreenTextScaled(restartText.c_str(),
        Vector2(m_nWinWidth / 2 - 150, m_nWinHeight / 2),
        1.0f,
        Colors::Black);

    m_pRenderer->EndFrame();
}

void CGame::RenderVictory() {
    m_pRenderer->BeginFrame();
    m_pRenderer->SetCameraPos(Vector3(m_vWinCenter));

    m_pRenderer->Draw(eSprite::Background_image, m_vWinCenter);

    const std::wstring title = L"Congratulations! You have won";
    m_pRenderer->DrawScreenTextScaled(title.c_str(), Vector2(m_nWinWidth / 2 - 350, m_nWinHeight / 4), 1.75f, Colors::Gold);

    // Display restart instruction
    const std::wstring restartText = L"Press Enter to play again";
    m_pRenderer->DrawScreenTextScaled(restartText.c_str(),
        Vector2(m_nWinWidth / 2 - 150, m_nWinHeight / 2),
        1.0f,
        Colors::White);

    m_pRenderer->EndFrame();
}


void CGame::RenderPause() {
    m_pRenderer->BeginFrame();

    // Draw the pause menu background
    m_pRenderer->Draw(eSprite::Pausemenu, Vector2(m_nWinWidth / 2, m_nWinHeight / 2));
    m_pRenderer->Draw(eSprite::Pausemenu, Vector2(m_vWinCenter.x, m_vWinCenter.y));

    // Display "Paused" text
    const std::wstring pausedText = L"PAUSED";
    m_pRenderer->DrawScreenTextScaled(
        pausedText.c_str(),
        Vector2(m_nWinWidth / 2 - 150, m_nWinHeight / 2 - 100),
        2.0f,
        Colors::Black
    );

    // Display resume instructions
    const std::wstring resumeText = L"Press ESC to Resume";
    m_pRenderer->DrawScreenTextScaled(
        resumeText.c_str(),
        Vector2(m_nWinWidth / 2 - 180, m_nWinHeight / 2 + 20),
        1.0f,
        Colors::Black
    );

    // Volume control instructions
    const std::wstring volumeText = L"Volume: Up/Down Arrow Keys";
    m_pRenderer->DrawScreenTextScaled(volumeText.c_str(),
        Vector2(m_nWinWidth / 2 - 180, m_nWinHeight / 2 + 60),
        0.75f,
        Colors::Black);

    // Display current volume
    const std::wstring volumeDisplay = L"Current Volume: " + std::to_wstring(static_cast<int>(volumeLevel * 100)) + L"%";
    m_pRenderer->DrawScreenTextScaled(volumeDisplay.c_str(),
        Vector2(m_nWinWidth / 2 - 180, m_nWinHeight / 2 + 100),
        0.75f,
        Colors::Black);
    /*
    // Add tutorial button instructions
    const std::wstring tutorialText = L"Press T for Tutorial";
    m_pRenderer->DrawScreenTextScaled(
        tutorialText.c_str(),
        Vector2(m_nWinWidth / 2 - 180, m_nWinHeight / 2 + 140),
        0.75f,
        Colors::Black
    );
    */

    m_pRenderer->EndFrame();
}


void CGame::RenderTutorial() {
    m_pRenderer->BeginFrame();

    // Draw the current tutorial page
    switch (m_nCurrentTutorialPage) {
    case 1:
        m_pRenderer->Draw(eSprite::Page1, Vector2(m_vWinCenter.x, m_vWinCenter.y));
        break;
    case 2:
        m_pRenderer->Draw(eSprite::Page2, Vector2(m_vWinCenter.x, m_vWinCenter.y));
        break;
    case 3:
        m_pRenderer->Draw(eSprite::Page3, Vector2(m_vWinCenter.x, m_vWinCenter.y));
        break;
    case 4:
        m_pRenderer->Draw(eSprite::Page4, Vector2(m_vWinCenter.x, m_vWinCenter.y));
        break;
    case 5:
        m_pRenderer->Draw(eSprite::Page5, Vector2(m_vWinCenter.x, m_vWinCenter.y));
        break;
    }

    // Add navigation instructions
    const std::wstring navText = L"Left/Right Arrow to Navigate | ESC to Exit";
    m_pRenderer->DrawScreenTextScaled(
        navText.c_str(),
        Vector2(m_nWinWidth / 2 - 250, m_nWinHeight - 50),
        0.75f,
        Colors::White
    );

    m_pRenderer->EndFrame();
}

/// Make the camera follow the player, but don't let it get too close to the
/// edge unless the world is smaller than the window, in which case we just
/// center everything.
void CGame::FollowCamera() {
    //Make sure the players real
    if (m_pPlayer == nullptr) {
        return;
    }

    //Camera should focus on the mouse
    Vector3 vCameraPos(*m_mousePos);

    /*
    if (m_vWorldSize.x > m_nWinWidth) { //world wider than screen
        vCameraPos.x = std::fmax(vCameraPos.x, m_nWinWidth / 2.0f); //stay away from the left edge
        vCameraPos.x = std::fmin(vCameraPos.x, m_vWorldSize.x - m_nWinWidth / 2.0f);  //stay away from the right edge
    } //if
    else vCameraPos.x = m_vWorldSize.x / 2.0f; //center horizontally.

    if (m_vWorldSize.y > m_nWinHeight) { //world higher than screen
        vCameraPos.y = std::fmax(vCameraPos.y, m_nWinHeight / 2.0f);  //stay away from the bottom edgell
        vCameraPos.y = std::fmin(vCameraPos.y, m_vWorldSize.y - m_nWinHeight / 2.0f); //stay away from the top edge
    } //if
    else vCameraPos.y = m_vWorldSize.y / 2.0f; //center vertically
    */

    //Consider the player position when moving the camera
    Vector3 targetPos = Vector3::Lerp(Vector3(m_pPlayer->m_vPos), vCameraPos, .125f);
    //Smoothly move the camera position to the target position over .5 seconds (kind of)
    Vector3 cameraPos = SmoothDamp(m_pRenderer->GetCameraPos(), targetPos, *cameraVelocity, 0.75f, m_pTimer->GetFrameTime());

    //Smoothly transition from current camera position to desired one
    Vector3 finalPos = Vector3::Lerp(m_pRenderer->GetCameraPos(), cameraPos, .05f);

    //Update the camera position
    m_pRenderer->SetCameraPos(finalPos); //camera to player
} //FollowCamera



void CGame::RenderFrame(){
  m_pRenderer->BeginFrame(); //required before rendering
  
  //Draw the background image for window
  m_pRenderer->Draw(eSprite::Background_image, Vector2(m_pRenderer->GetCameraPos()));

  m_pObjectManager->draw(); //draw all objects
  m_pUIManager->draw();
  m_pParticleEngine->Draw();
  //DisplayPos();


  m_pRenderer->EndFrame(); //required after rendering
} //RenderFrame

/// This function will be called regularly to process and render a frame
/// of animation, which involves the following. Handle keyboard input.
/// Notify the  audio player at the start of each frame so that it can prevent
/// multiple copies of a sound from starting on the same frame.  
/// Move the game objects. Render a frame of animation.


void CGame::ProcessFrame() {
    KeyboardHandler(); //handle keyboard input

    // Volume control for menus and pause state
    if (m_eGameState == GameState::Menu || m_eGameState == GameState::Paused) {
        // Increase volume
        if (m_pKeyboard->TriggerDown(VK_UP)) {
            volumeLevel = std::clamp(volumeLevel + 0.1f, 0.0f, 1.0f);
            m_pAudio->setVolume(eSound::Background_music, volumeLevel);
            std::cout << "Volume increased to: " << volumeLevel << std::endl;
        }

        // Decrease volume
        if (m_pKeyboard->TriggerDown(VK_DOWN)) {
            volumeLevel = std::clamp(volumeLevel - 0.1f, 0.0f, 1.0f);
            m_pAudio->setVolume(eSound::Background_music, volumeLevel);
            std::cout << "Volume decreased to: " << volumeLevel << std::endl;
        }
    }



    if (m_eGameState == GameState::Menu) {
        RenderMenu(); // Render the main menu
        if (m_pKeyboard->TriggerDown(VK_RETURN)) { // Start game on 'Enter'
            m_eGameState = GameState::Playing;
            BeginGame(); // Start a new game
        }

        // Open Tutorial on 'T'
        if (m_pKeyboard->TriggerDown('T')) {
            m_ePreviousGameState = m_eGameState;
            m_eGameState = GameState::Tutorial;
            m_nCurrentTutorialPage = 1; // Start on first page
        }

        //Open Tutorial on 'C'
        if (m_pKeyboard->TriggerDown('C')) {
            m_ePreviousGameState = m_eGameState;
            m_eGameState = GameState::Credits;
        }
    }
    else if (m_eGameState == GameState::Tutorial) {
        RenderTutorial();

        // Navigate tutorial pages
        if (m_pKeyboard->TriggerDown(VK_RIGHT)) {
            // Move to next page, max out at 5
            m_nCurrentTutorialPage = (m_nCurrentTutorialPage + 1 > 5) ? 5 : m_nCurrentTutorialPage + 1;
        }

        if (m_pKeyboard->TriggerDown(VK_LEFT)) {
            // Move to previous page, min out at 1
            m_nCurrentTutorialPage = (m_nCurrentTutorialPage - 1 < 1) ? 1 : m_nCurrentTutorialPage - 1;
        }

        // Exit tutorial on Escape
        if (m_pKeyboard->TriggerDown(VK_ESCAPE)) {
            m_eGameState = m_ePreviousGameState;
        }
    }
    else if (m_eGameState == GameState::Credits) {
        RenderCredits();

        if (m_pKeyboard->TriggerDown(VK_RIGHT)) {
            // Move to next page, max out at 5
            m_nCurrentCreditPage = (m_nCurrentCreditPage + 1) % 2;
        }

        if (m_pKeyboard->TriggerDown(VK_LEFT)) {
            // Move to previous page, min out at 1
            m_nCurrentCreditPage = max(0,(m_nCurrentCreditPage - 1) % 2);
        }

        // Exit tutorial on Escape
        if (m_pKeyboard->TriggerDown(VK_ESCAPE)) {
            m_eGameState = m_ePreviousGameState;
        }
    }
    else if (m_eGameState == GameState::Playing) {
        // Check for pause input
        //m_pAudio->play(eSound::Background_music, true);
        if (m_pKeyboard->TriggerDown(VK_ESCAPE)) {
            m_eGameState = GameState::Paused;
            m_pAudio->stop(eSound::Background_music); // Stop background music when paused
            return;
        }

        m_pAudio->BeginFrame(); // Notify audio player that frame has begun

        m_pTimer->Tick([&]() { // <--- all the time-dependent function calls should go here
            b2World_Step(worldId, m_pTimer->GetFrameTime(), 4);
            FollowCamera();
            m_pObjectManager->move();
            m_pParticleEngine->step();
            });

        RenderFrame(); // Render a frame of animation
    }
    else if (m_eGameState == GameState::Paused) {
        
        RenderPause();
        // Unpause on Escape
        if (m_pKeyboard->TriggerDown(VK_ESCAPE)) {
            m_eGameState = GameState::Playing;
           m_pAudio->loop(eSound::Background_music);  // or use loop() if you prefer
        }

        // Open Tutorial from Pause menu
        if (m_pKeyboard->TriggerDown('T')) {
            m_ePreviousGameState = m_eGameState;
            m_eGameState = GameState::Tutorial;
            m_nCurrentTutorialPage = 1; // Start on first page
        }
    }
    else if (m_eGameState == GameState::GameOver) {
        RenderGameOver();
        if (m_pKeyboard->TriggerDown(VK_RETURN)) {
            m_eGameState = GameState::Playing;
            m_pAudio->stop();
            BeginGame();

            // Restart music
            //m_pAudio->loop(eSound::Background_music);
        }
    }
    else if (m_eGameState == GameState::Victory) {
        RenderVictory();
        if (m_pKeyboard->TriggerDown(VK_RETURN)) {
            m_eGameState = GameState::Playing;
            BeginGame();

            // Restart music
            //m_pAudio->loop(eSound::Background_music);
        }
    }
}//ProcessFrame