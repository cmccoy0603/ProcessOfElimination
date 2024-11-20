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
    //drawShop();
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
    float topPadding = 30;   ///<Just some arbitrary number for how far from the tp[ it should be
    float rightPadding = (m_nWinWidth - width) - 40;    ///<Get how far from the right side to start displaying. And some other arbitrary padding
   

    m_pRenderer->DrawScreenTextScaled(wideString.c_str(), Vector2(rightPadding, topPadding), 1.0f, Colors::White); //draw to screen and set text color to white
}
/*
void UIManager::drawEnergy() {
    float energyBarWidth = 200.0f;  // Width of the energy bar
    float energyBarHeight = 20.0f;  // Height of the energy bar

    // Adjust X and Y to be in the UI space
    float energyBarX = m_nWinWidth - energyBarWidth - 40;  // X position on the screen
    float energyBarY = 60;  // Y position on the screen (space for UI elements like scrap)

    // Draw the background of the energy bar (gray color)
    m_pRenderer->DrawRectangle(Vector2(energyBarX + energyBarWidth / 2, energyBarY + energyBarHeight / 2), energyBarWidth, energyBarHeight); // Background box

    // Calculate the width of the filled portion based on the player's energy
    float filledEnergyWidth = energyBarWidth * (m_pPlayer->energy / 100.0f);  // Assuming energy is between 0 and 100
    m_pRenderer->DrawRectangle(Vector2(energyBarX + filledEnergyWidth / 2, energyBarY + energyBarHeight / 2), filledEnergyWidth, energyBarHeight); // Filled portion
}


void UIManager::drawHealth() {
    float healthBarWidth = 200.0f;  // Width of the health bar
    float healthBarHeight = 20.0f;  // Height of the health bar

    // Adjust X and Y to be in the UI space
    float healthBarX = m_nWinWidth - healthBarWidth - 760;  // X position on the screen
    float healthBarY = 10;  // Y position on the screen (space for other UI elements)

    // Draw the background of the health bar (dark red color)
    m_pRenderer->DrawRectangle(Vector2(healthBarX + healthBarWidth / 2, healthBarY + healthBarHeight / 2), healthBarWidth, healthBarHeight); // Background box

    // Calculate the width of the filled portion based on the player's health
    float filledHealthWidth = healthBarWidth * (m_pPlayer->gethealth() / 100.0f);  // Assuming health is between 0 and 100
    m_pRenderer->DrawRectangle(Vector2(healthBarX + filledHealthWidth / 2, healthBarY + healthBarHeight / 2), filledHealthWidth, healthBarHeight); // Filled portion
}
*/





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


    // Create the wide string we want to display
    std::wstring wideString = L"Batteries: " + std::to_wstring(m_pPlayer->getrecharge());
    // Get how wide it'd be if we displayed it
    float width = m_pRenderer->MeasureTextWidth(wideString.c_str());
    // Calculate padding from the right-hand side of the screen
    float topPadding = 40;   ///< Just some arbitrary number for how far from the top it should be
    float rightPadding = (m_nWinWidth - width) - 885;    ///< Get how far from the right side to start displaying. And some other arbitrary padding

    m_pRenderer->DrawScreenTextScaled(wideString.c_str(), Vector2(rightPadding, topPadding), 1.0f, Colors::White); // Draw to screen and set text color to white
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
        m_pRenderer->DrawScreenTextScaled((*i)->GetText().c_str(), drawPos, textScale, Colors::White); //draw to screen and make text white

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