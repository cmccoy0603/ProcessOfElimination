#include "UIManager.h"
#include "Renderer.h"
#include "Timer.h"

UIManager::UIManager() {
    bottomOfScreen = Vector2(0, m_nWinHeight);
    //calcShop();
} //constructor

UIManager::~UIManager() {
} //destructor


void UIManager::draw() {
    drawScrap();
    drawEnergy();
	drawHealth();
	drawBattery();
    drawCurrentWeapon();

    if (showInteractPopup) {
        drawPopup();
        showInteractPopup = false;
    }

    if (showShop) {
        drawShop();
        showShop = false;
    }
    //m_pRenderer->DrawBox(m_vWinCenter, 50);
    //drawShop();

    if (!currentUpgradeNotification.empty()) {
        drawUpgradeNotification();
    }


}

void UIManager::drawUpgradeNotification() {
    // Decrement timer
    upgradeNotificationTimer -= m_pTimer->GetFrameTime();

    // Clear notification if timer expires
    if (upgradeNotificationTimer <= 0.0f) {
        currentUpgradeNotification.clear();
        return;
    }

    // Draw the notification at the center of the screen, slightly below the center
    Vector2 notificationPos = m_vWinCenter;
    notificationPos.y += -150.0f; // Move it down a bit
    notificationPos.x += -170.0f;

    // Draw with a fading effect as timer approaches 0
    float alpha = std::min(1.0f, upgradeNotificationTimer / (UPGRADE_NOTIFICATION_DURATION / 2.0f));

    m_pRenderer->DrawScreenTextScaled(currentUpgradeNotification.c_str(), notificationPos, 1.5f, Colors::Yellow);

    float topPadding = 65;   ///< Just some arbitrary number for how far from the top it should be
    float rightPadding = 100;    ///< Get how far from the right side to start displaying. And some other arbitrary padding
    //m_pRenderer->DrawScreenTextScaled(currentUpgradeNotification.c_str(), Vector2(rightPadding, topPadding), 1.5f, Colors::Yellow);
 

    }



void UIManager::showUpgradeNotification(const std::wstring& upgradeText) {
    currentUpgradeNotification = upgradeText;
    upgradeNotificationTimer = UPGRADE_NOTIFICATION_DURATION;

    std::wcout << L"Upgrade Notification: " << upgradeText << std::endl;
}

void UIManager::drawScrap() {
    if (m_scrapAmt == nullptr) {
        return;
    }
    //Create the wide string we want to display
    std::wstring wideString = L"Scrap: " + std::to_wstring(*m_scrapAmt);
    //get how wide it'd be if we displayed it
    float width = m_pRenderer->MeasureTextWidth(wideString.c_str());
    //calculate padding from the right hand side of the screen
    float topPadding = 0;   ///<Just some arbitrary number for how far from the tp[ it should be
    float rightPadding = (m_nWinWidth - width) - 40;    ///<Get how far from the right side to start displaying. And some other arbitrary padding
   

    m_pRenderer->DrawScreenTextScaled(wideString.c_str(), Vector2(rightPadding, topPadding), 1.0f, Colors::White); //draw to screen and set text color to white
}


void UIManager::drawHealth() {
    // Constants for health bar appearance
    float healthBarHeight = 20.0f;

    // Position the health bar in the top left corner
    float healthBarX = -500.0f;  // Left margin
    float healthBarY = 350.0f;  // Top margin

    // Get the player's maximum health
    float maxHealth = m_pPlayer->getMaxHealth();

    // Calculate the width of the health bar based on the maximum health
    float healthBarWidth = 200.0f * (maxHealth / 100.0f);  // Assuming 200.0f is the width for 100 max health

    // Draw the background bar outline (black)
    m_pRenderer->DrawScreenRectangle(
        Vector2(healthBarX + (healthBarWidth / 2), healthBarY + (healthBarHeight / 2)),
        healthBarWidth,
        healthBarHeight,
        Vector4(0.0f, 0.0f, 0.0f, 1.0f)
    );

    // Calculate filled portion of health bar
    float healthPercentage = m_pPlayer->gethealth() / maxHealth;
    currHealthPercentage = lerp(currHealthPercentage, healthPercentage, .125f);
    float filledHealthWidth = healthBarWidth * currHealthPercentage;

    // Fill the bar with red
    if (healthPercentage > 0) {
        m_pRenderer->DrawHealth(
            Vector2(healthBarX + (filledHealthWidth / 2), healthBarY + (healthBarHeight / 2)),
            filledHealthWidth,
            healthBarHeight,
            Vector4(1.0f, 0.0f, 0.0f, 1.0f)  // Bright red
        );
    }



    //The new health bar sprite code. Looks a little weird though
    /*
    // Position the health bar in the top left corner of the screen
    float healthBarX = -400.0f;  // Left margin from screen edge
    float healthBarY = 365.0f;  // Top margin from screen edge

    // Get the player's maximum health
    float maxHealth = m_pPlayer->getMaxHealth();

    // Calculate the percentage of current health
    float healthPercentage = m_pPlayer->gethealth() / maxHealth;

    // Determine which frame to use based on health percentage
    int frameIndex = static_cast<int>((1.0f - healthPercentage) * 6); // 0-6 frames
    frameIndex = std::min(frameIndex, 6); // Ensure we don't go out of bounds

    // Store current camera position
    Vector3 oldCameraPos = m_pRenderer->GetCameraPos();

    // Temporarily move camera to origin for screen space drawing
    m_pRenderer->SetCameraPos(Vector3::Zero);

    // Sprite descriptor for health bar
    LSpriteDesc2D healthSprite;
    healthSprite.m_nSpriteIndex = (UINT)eSprite::Playerhealthbarsheet;
    healthSprite.m_vPos = Vector2(healthBarX, healthBarY);
    healthSprite.m_fXScale = 0.5f;  // Adjust scale as needed
    healthSprite.m_fYScale = 0.5f;

    // Set the specific frame for the current health percentage
    healthSprite.m_nCurrentFrame = frameIndex;

    // Draw the health bar sprite
    m_pRenderer->Draw(&healthSprite);

    // Restore camera position
    m_pRenderer->SetCameraPos(oldCameraPos);
    */
}


void UIManager::drawEnergy() {
    // Constants for energy bar appearance
    float energyBarHeight = 20.0f;

    // Position the energy bar below the health bar in the top left corner
    float energyBarX = -500.0f;  // Same left margin as health bar
    float energyBarBaseY = 320.0f;  // Below health bar (20 + 20 + 10 padding)

    //Handle shake logic
    if (isShaking) {
        shakeTime -= m_pTimer->GetFrameTime();
        //Stop shaking man
        if (shakeTime <= 0.0f) {
            isShaking = false;
            shakeAmplitude = 0.0f;
        }
    }

    //Calculate the y-offset
    float shakeOffsetY = 0.0f;
    if (isShaking) {
        float frequency = 75.0f;
        //We love waves here
        shakeOffsetY = sinf(shakeTime * frequency) * shakeAmplitude;
    }

    float energyBarY = energyBarBaseY + shakeOffsetY;

    // Get the player's maximum energy
    float maxEnergy = m_pPlayer->getMaxEnergy();

    // Calculate the width of the energy bar based on the maximum energy
    float energyBarWidth = 200.0f * (maxEnergy / 100.0f);  // Assuming 200.0f is the width for 100 max energy

    // Draw the background bar outline (black)
    m_pRenderer->DrawScreenRectangle(
        Vector2(energyBarX + (energyBarWidth / 2), energyBarY + (energyBarHeight / 2)),
        energyBarWidth,
        energyBarHeight,
        Vector4(0.0f, 0.0f, 0.0f, 1.0f)
    );

    // Calculate filled portion of energy bar
    float energyPercentage = m_pPlayer->energy / maxEnergy;
    currEnergyPercentage = lerp(currEnergyPercentage, energyPercentage, .5f);
    float filledEnergyWidth = energyBarWidth * currEnergyPercentage;

    // Fill the bar with blue
    if (energyPercentage > 0) {
        m_pRenderer->DrawEnergy(
            Vector2(energyBarX + (filledEnergyWidth / 2), energyBarY + (energyBarHeight / 2)),
            filledEnergyWidth,
            energyBarHeight,
            Vector4(0.0f, 0.0f, 1.0f, 1.0f)  // Bright blue
        );
    }



    //The energy code with the sprites. But it looks a little wack
    /*
    // Position the energy bar below the health bar in the top left corner
    float energyBarX = -400.0f;  // Same left margin as health bar
    float energyBarBaseY = 335.0f;  // Below health bar (20 + 20 + 10 padding)

    // Handle shake logic
    if (isShaking) {
        shakeTime -= m_pTimer->GetFrameTime();
        if (shakeTime <= 0.0f) {
            isShaking = false;
            shakeAmplitude = 0.0f;
        }
    }

    // Calculate the y-offset
    float shakeOffsetY = 0.0f;
    if (isShaking) {
        float frequency = 75.0f;
        shakeOffsetY = sinf(shakeTime * frequency) * shakeAmplitude;
    }

    float energyBarY = energyBarBaseY + shakeOffsetY;

    // Get the player's maximum energy
    float maxEnergy = m_pPlayer->getMaxEnergy();

    // Calculate the percentage of current energy
    float energyPercentage = m_pPlayer->energy / maxEnergy;

    // Determine which frame to use based on energy percentage
    int frameIndex = static_cast<int>((1.0f - energyPercentage) * 6); // 0-6 frames
    frameIndex = std::min(frameIndex, 6); // Ensure we don't go out of bounds

    // Store current camera position
    Vector3 oldCameraPos = m_pRenderer->GetCameraPos();

    // Temporarily move camera to origin for screen space drawing
    m_pRenderer->SetCameraPos(Vector3::Zero);

    // Sprite descriptor for energy bar
    LSpriteDesc2D energySprite;
    energySprite.m_nSpriteIndex = (UINT)eSprite::Playerenergybarsheet;
    energySprite.m_vPos = Vector2(energyBarX, energyBarY);
    energySprite.m_fXScale = 0.5f;  // Adjust scale as needed
    energySprite.m_fYScale = 0.5f;

    // Set the specific frame for the current energy percentage
    energySprite.m_nCurrentFrame = frameIndex;

    // Draw the energy bar sprite
    m_pRenderer->Draw(&energySprite);

    // Restore camera position
    m_pRenderer->SetCameraPos(oldCameraPos);
    */
}

void UIManager::drawPopup() {
    // Create the wide string we want to display
    std::wstring wideString = converter.from_bytes(interactText);
    //Get how wide it'd be if we displayed it
    float scale = m_pRenderer->GetTextScale(600, 400, wideString);
    //Calculate where we want to place it?

    //Start pos
    Vector2 startPos = m_vWinCenter;
    startPos.x -= 300;

    m_pRenderer->DrawScreenTextScaled(wideString.c_str(), startPos, scale, Colors::White); // Draw to screen and set text color to white
}

void UIManager::drawShop() {
    int lineNum = 0;
    for (auto const& l : shopLines) {
        // Create the wide string we want to display
        std::wstring wideString = converter.from_bytes(l);
        //Get how wide it'd be if we displayed it
        //float scale = m_pRenderer->GetTextScale(600, 400, wideString);
        //Calculate where we want to place it?

        //Start pos
        Vector2 startPos = m_vWinCenter;
        startPos.y += (lineNum*80.0) - (shopLines.size()*80.0/2.0);
        startPos.x -= 300;

        m_pRenderer->DrawScreenTextScaled(wideString.c_str(), startPos, 2.0, Colors::White); // Draw to screen and set text color to white
        lineNum++;
    }
}

//Display what weapon is currently equipped
void UIManager::drawCurrentWeapon() {
    //Get the width
    // Create the wide string we want to display
    std::wstring wideString = L"Weapon";

    if (!m_pPlayer) {
        return;
    }

    if (m_pPlayer->getHeldWeapon() == nullptr || m_pPlayer->isDead()) {
        return;
    }

    switch (m_pPlayer->getHeldWeapon()->weaponType) {
        case eGameObjects::Rifle:
            wideString = L"Pistol";
            break;
        case eGameObjects::Shotgun:
            wideString = L"Shotgun";
            break;
        case eGameObjects::Sniper:
            wideString = L"Sniper";
            break;
        case eGameObjects::PelletGun:
            wideString = L"Pellet Gun";
            break;
        case eGameObjects::BurstRifle:
            wideString = L"Burst Rifle";
            break;
        case eGameObjects::BetterRifle:
            wideString = L"Assault Rifle";
            break;
        case eGameObjects::MachineGun:
            wideString = L"Machine Gun";
            break;
        case eGameObjects::RocketLauncher:
            wideString = L"Rocket Launcher";
            break;
    }
    //Get how wide it'd be if we displayed it
    float scale = 1.03;
    //Calculate where we want to place it?

    //Start pos
    Vector2 startPos = m_vWinCenter;
    startPos.x -= 35;
    startPos.y += 300;

    m_pRenderer->DrawScreenTextScaled(wideString.c_str(), startPos, scale, Colors::White); // Draw to screen and set text color to white
}


/*
void UIManager::drawEnergy() {
   
    // Create the wide string we want to display
    std::wstring wideString = L"Energy: " + std::to_wstring(m_pPlayer->energy);
    // Get how wide it'd be if we displayed it
    float width = m_pRenderer->MeasureTextWidth(wideString.c_str());
    // Calculate padding from the right-hand side of the screen
    float topPadding = 60;   ///< Just some arbitrary number for how far from the top it should be
    float rightPadding = (m_nWinWidth - width) - 40;    ///< Get how far from the right side to start displaying. And some other arbitrary padding

    m_pRenderer->DrawScreenTextScaled(wideString.c_str(), Vector2(rightPadding, topPadding), 1.0f, Colors::White); // Draw to screen and set text color to white
}


void UIManager::drawHealth() {
    

    // Create the wide string we want to display
    std::wstring wideString = L"Health: " + std::to_wstring(m_pPlayer->gethealth());
    // Get how wide it'd be if we displayed it
    float width = m_pRenderer->MeasureTextWidth(wideString.c_str());
    // Calculate padding from the right-hand side of the screen
    float topPadding = 10;   ///< Just some arbitrary number for how far from the top it should be
    float rightPadding = (m_nWinWidth - width) - 760;    ///< Get how far from the right side to start displaying. And some other arbitrary padding

    m_pRenderer->DrawScreenTextScaled(wideString.c_str(), Vector2(rightPadding, topPadding), 1.0f, Colors::White); // Draw to screen and set text color to white
}


void UIManager::drawBattery() {
    // Position the battery bar below the energy bar in the top left corner
    float batteryBarX = -470.0f;  // Same left margin as health and energy bars
    float batteryBarBaseY = 295.0f;  // Below energy bar (20 + 20 + 10 padding)

    // Get the player's current battery count
    int batteryCount = m_pPlayer->getrecharge();

    // Determine which frame to use based on battery count
    int frameIndex = (std::min(batteryCount, 3)) - 1; // Ensure we don't go out of bounds

    // Store current camera position
    Vector3 oldCameraPos = m_pRenderer->GetCameraPos();

    // Temporarily move camera to origin for screen space drawing
    m_pRenderer->SetCameraPos(Vector3::Zero);

    // Sprite descriptor for battery bar
    LSpriteDesc2D batterySprite;
    batterySprite.m_nSpriteIndex = (UINT)eSprite::Playerbatterybarsheet;
    batterySprite.m_vPos = Vector2(batteryBarX, batteryBarBaseY);
    batterySprite.m_fXScale = 0.04f;  // Adjust scale as needed
    batterySprite.m_fYScale = 0.04f;

    // Set the specific frame for the current battery count
    batterySprite.m_nCurrentFrame = frameIndex;

    // Draw the battery bar sprite
    m_pRenderer->Draw(&batterySprite);

    // Restore camera position
    m_pRenderer->SetCameraPos(oldCameraPos);
}

*/
void UIManager::drawBattery() {

    //m_pRenderer->DrawSprite(eSprite::Battery_Icon, Vector2(batteryIconX, batteryIconY), 0.5f);
    // Create the wide string we want to display
    std::wstring wideString = L"Batteries: " + std::to_wstring(m_pPlayer->getrecharge());
    // Get how wide it'd be if we displayed it
    float width = m_pRenderer->MeasureTextWidth(wideString.c_str());
    // Calculate padding from the right-hand side of the screen
    float topPadding = 65;   ///< Just some arbitrary number for how far from the top it should be
    float rightPadding = (m_nWinWidth - width) - 875;    ///< Get how far from the right side to start displaying. And some other arbitrary padding

    m_pRenderer->DrawScreenTextScaled(wideString.c_str(), Vector2(rightPadding, topPadding), 0.8f, Colors::White); // Draw to screen and set text color to white
}


//This function initializes the shop basically. Any changes made to the shop UI need to be made here
//This is currently just a wireframe function that isn't what we want to do later, just for milestone 1
/*void UIManager::calcShop() {
    shopElements = 4;   ///<If you want to add more items to the shop just edit this and add on an aditional box in the bottom
    shopPadding = 35;         ///<The amount of padding inbetween each box element
    
    //Get the total size we're working with here
    shopWidth = m_nWinWidth * .80;   ///<Only want to use 80 percent of the screen width
    shopXOffset = m_nWinWidth * .10; ///<Offset the start position to be 10% off from the edge of the screen (Since its (100-80) / 2 y'know)


    shopItemWidth = (shopWidth / shopElements) - shopPadding;      ///<Find how much width to allocate to each item to fit with the padding
    Vector2 constraint(shopItemWidth, shopYPadding - 10);  ///<How big the box should be that contains the shop item. For now just the width and some arbitrary height (that can be changes)


    
    ShopItem* basicTurret = new ShopItem(L"1\nBasic Turret\n20 Scrap", 20, constraint);
    ShopItem* fireRate = new ShopItem(L"2\nFire Rate Booster\n30 Scrap", 20, constraint);
    ShopItem* shotGunTurret = new ShopItem(L"3\nShotgun Turret\n25 Scrap", 20, constraint);
    ShopItem* sniperTurret = new ShopItem(L"4\nSniper Turret\n40 Scrap", 20, constraint);

    //Get the smallest text scale that is requried for them all to fit. So they're uniformly sized
    textScale = std::min({
        basicTurret->GetScale(),
        fireRate->GetScale(),
        shotGunTurret->GetScale(),
        sniperTurret->GetScale() });

    itemsInShop.push_back(basicTurret);
    itemsInShop.push_back(fireRate);
    itemsInShop.push_back(shotGunTurret);
    itemsInShop.push_back(sniperTurret);
}*/

/*void UIManager::drawShop() {      //old
    Vector2 drawPos = bottomOfScreen;   ///<The position we're currently drawing at for each shop item
    drawPos.y -= shopYPadding;
    drawPos.x += shopXOffset;

    //Loop through the shop items to be drawn
    for (auto i = itemsInShop.begin(); i != itemsInShop.end(); i++) {
        //Draw the text
        m_pRenderer->DrawScreenTextScaled((*i)->GetText().c_str(), drawPos, textScale, Colors::Black); //draw to screen and make text white

        //Draw the box (IDK how to do this and maybe its not necessary?)
        //Vector2 boxCenter(drawPos.x + (shopItemWidth / 2.0f), drawPos.y);
        //m_pRenderer->DrawBox(boxCenter, shopItemWidth);
        
        //Update the pos
        drawPos.x += (shopItemWidth)+(shopPadding);
    }
}*/


ShopItem::ShopItem(const wstring text, float padding, Vector2 constraints) {
    this->padding = padding;
    this->text = text;

    //Calculate the width of the text
    width = m_pRenderer->MeasureTextWidth(text.c_str());
    width += padding;

    scale = m_pRenderer->GetTextScale(constraints.x, constraints.y, text);
}

//Deconstructor does nothing
ShopItem::~ShopItem() {

}