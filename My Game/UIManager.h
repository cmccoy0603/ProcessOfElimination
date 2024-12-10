/// \file ObjectManager.h
/// \brief Interface for the object manager CObjectManager.

#pragma once

#include <list>

#include "Component.h"
#include "Common.h"
#include "Settings.h"
#include <iostream>
#include "Player.h"
#include <locale>
#include <codecvt>

using namespace std;


//Forward declare the classes in here (because they need to know eachother
class UIManager;
class ShopItem;

/// \brief The UI Manager
///
/// Responsible for drawing UI elements to the screen

class UIManager :
    public LComponent,
    public CCommon,
    public LSettings {

private:
    void drawScrap();
    //void calcShop();
    Vector2 bottomOfScreen;

    std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> converter;

    //All the variables for drawing the shop. This is funky
    //int shopElements;               ///<Number of elements in the shop
    //float shopPadding;              ///<Padding between each item in shop
    //float shopWidth;                ///<Total screen width of shop
    //float shopItemWidth;            ///<Width of each item in shop (The box)
    //vector<ShopItem*> itemsInShop;  ///<All the items in shop
    //const float shopYPadding = 90; ///<The amount of padding from the bottom of the screen that the shop displays at.
    //float shopXOffset;
    float textScale = 1;
    float currHealthPercentage = 1.0f;
    float currEnergyPercentage = 1.0f;
 
    void drawEnergy();
    void drawHealth();
    //void drawBattery();
    void drawPopup();

    void drawCurrentWeapon();

    std::wstring currentUpgradeNotification;
    float upgradeNotificationTimer = 0.0f;
    const float UPGRADE_NOTIFICATION_DURATION = 2.0f; // 2 seconds display time
    void drawShop();
public:
    UIManager(); ///< Constructor.
    ~UIManager(); ///< Destructor.


    void drawBattery();
    bool showInteractPopup = false;
    string interactText = "";
    bool showShop = false;
    vector<string> shopLines;

    float shakeTime;
    float shakeAmplitude = 0.0f;
    bool isShaking = false;
    
    void draw(); ///< Draw all UI Elements.
	void showUpgradeNotification(const std::wstring& upgradeText);///< Show an upgrade notification on the screen
	void UIManager::drawUpgradeNotification(); ///< Draw the upgrade notification on the screen

}; //CObjectManager

class ShopItem :
    public LComponent,
    public CCommon {

private:
    float width;
    float padding;
    float scale;
    wstring text;
public:
    ShopItem(const wstring text, float padding, Vector2 constraints); ///< Constructor. Takes in a string to display and also the padding between text and width
    ~ShopItem(); ///< Destructor.

    float GetWidth() { return width; }
    float GetScale() { return scale; }
    float GetPadding() { return padding; }
    wstring GetText() { return text; }

}; //Shop Item