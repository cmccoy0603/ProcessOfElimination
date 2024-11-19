#include "UIManager.h"
#include "Renderer.h"

UIManager::UIManager() {
    bottomOfScreen = Vector2(0, m_nWinHeight);
    calcShop();
} //constructor

UIManager::~UIManager() {
} //destructor


void UIManager::draw() {
    drawScrap();
    drawEnergy();
	drawHealth();
	drawBattery();
    //m_pRenderer->DrawBox(m_vWinCenter, 50);
    drawShop();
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
   

    m_pRenderer->DrawScreenTextScaled(wideString.c_str(), Vector2(rightPadding, topPadding), 1.0f, Colors::Black); //draw to screen and set text color to white
}
void UIManager::drawHealth() {
    // Constants for health bar appearance
    float healthBarWidth = 200.0f;
    float healthBarHeight = 20.0f;

    // Position the health bar in the top left corner
    float healthBarX = -500.0f;  // Left margin
    float healthBarY = 350.0f;  // Top margin

    // Draw the background bar (empty health - dark red) (colors for some reason are not working)
    const Vector4 emptyHealthColor(0.3f, 0.0f, 0.0f, 1.0f); // Dark red
    m_pRenderer->DrawScreenRectangle(
        Vector2(healthBarX + (healthBarWidth / 2), healthBarY + (healthBarHeight / 2)),
        healthBarWidth,
        healthBarHeight,
        emptyHealthColor
    );

    // Calculate filled portion of health bar
    float healthPercentage = m_pPlayer->gethealth() / 100.0f;  // Assuming max health is 100
    float filledHealthWidth = healthBarWidth * healthPercentage;

    // Draw the filled portion (current health - bright red)
    if (healthPercentage > 0) {
        const Vector4 fullHealthColor(1.0f, 0.0f, 0.0f, 1.0f); // Bright red
        m_pRenderer->DrawScreenRectangle(
            Vector2(healthBarX + (filledHealthWidth / 2), healthBarY + (healthBarHeight / 2)),
            filledHealthWidth,
            healthBarHeight,
            fullHealthColor
        );
    }

    // Draw health text
    std::wstring healthText = L"Health: " + std::to_wstring((int)m_pPlayer->gethealth());
    m_pRenderer->DrawScreenTextScaled(
        healthText.c_str(),
        Vector2(healthBarX + healthBarWidth + 10, healthBarY),
        1.0f,
        Colors::White
    );
}

void UIManager::drawEnergy() {
    // Constants for energy bar appearance
    float energyBarWidth = 200.0f;
    float energyBarHeight = 20.0f;

    // Position the energy bar below the health bar in the top left corner
    float energyBarX = -500.0f;  // Same left margin as health bar
    float energyBarY = 320.0f;  // Below health bar (20 + 20 + 10 padding)

    // Draw the background bar (empty energy - dark blue)
    const Vector4 emptyEnergyColor(0.0f, 0.0f, 0.3f, 1.0f); // Dark blue
    m_pRenderer->DrawScreenRectangle(
        Vector2(energyBarX + (energyBarWidth / 2), energyBarY + (energyBarHeight / 2)),
        energyBarWidth,
        energyBarHeight,
        emptyEnergyColor
    );

    // Calculate filled portion of energy bar
    float energyPercentage = m_pPlayer->energy / 100.0f;  // Assuming max energy is 100
    float filledEnergyWidth = energyBarWidth * energyPercentage;

    // Draw the filled portion (current energy - bright blue)
    if (energyPercentage > 0) {
        const Vector4 fullEnergyColor(0.0f, 0.0f, 1.0f, 1.0f); // Bright blue
        m_pRenderer->DrawScreenRectangle(
            Vector2(energyBarX + (filledEnergyWidth / 2), energyBarY + (energyBarHeight / 2)),
            filledEnergyWidth,
            energyBarHeight,
            fullEnergyColor
        );
    }

    // Draw energy text
    std::wstring energyText = L"Energy: " + std::to_wstring(m_pPlayer->energy);
    m_pRenderer->DrawScreenTextScaled(
        energyText.c_str(),
        Vector2(energyBarX + energyBarWidth + 10, energyBarY),
        1.0f,
        Colors::White
    );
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
*/

void UIManager::drawBattery() {


    // Create the wide string we want to display
    std::wstring wideString = L"Batteries: " + std::to_wstring(m_pPlayer->getrecharge());
    // Get how wide it'd be if we displayed it
    float width = m_pRenderer->MeasureTextWidth(wideString.c_str());
    // Calculate padding from the right-hand side of the screen
    float topPadding = 65;   ///< Just some arbitrary number for how far from the top it should be
    float rightPadding = (m_nWinWidth - width) - 875;    ///< Get how far from the right side to start displaying. And some other arbitrary padding

    m_pRenderer->DrawScreenTextScaled(wideString.c_str(), Vector2(rightPadding, topPadding), 0.8f, Colors::Black); // Draw to screen and set text color to white
}


//This function initializes the shop basically. Any changes made to the shop UI need to be made here
//This is currently just a wireframe function that isn't what we want to do later, just for milestone 1
void UIManager::calcShop() {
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
}

void UIManager::drawShop() {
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
}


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