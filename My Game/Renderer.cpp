/// \file Renderer.cpp
/// \brief Code for the renderer class CRenderer.

#include "Renderer.h"
#include "ComponentIncludes.h"
#include "Abort.h"

using namespace std;

CRenderer::CRenderer() :
	LSpriteRenderer(eSpriteMode::Batched2D) {
} //constructor

/// Load the specific images needed for this game.
/// This is where eSpriteType values from GameDefines.h get
/// tied to the names of sprite tags in gamesettings.xml. Those
/// sprite tags contain the name of the corresponding image file.
/// If the image tag or the image file are missing, then
/// the game should abort from deeper in the Engine code,
/// leaving you with a dialog box that tells you what
/// went wrong.

void CRenderer::LoadImages() {
	BeginResourceUpload();

    //Place to add images for sprites
	//Load(eSprite::LogoSprite, "logo");
	Load(eSprite::Ball, "ball");
	Load(eSprite::Rat, "rat");
	//Load(eSprite::Snake_head, "snake_head");
	//Load(eSprite::Snake_tail, "snake_tail");
    //Load(eSprite::Snake_body, "snake_body");
    Load(eSprite::Line, "line");
    Load(eSprite::Background_image, "background_image");
    Load(eSprite::Main_menu_image, "main_menu_image");
    //Load(eSprite::Victory_menu_image, "victory_menu_image");
    Load(eSprite::Death_Image, "death_image");
    Load(eSprite::Tile, "tile");
    Load(eSprite::Smoke, "smoke");
    Load(eSprite::Spark, "spark");
    Load(eSprite::GreenLine, "greenline");
    Load(eSprite::BlueLine, "blueline");
    Load(eSprite::RedLine, "redline");
    Load(eSprite::Enemy_Roach, "enemy_roach");
    Load(eSprite::Enemy_Snake, "enemy_snake");
    Load(eSprite::Chest, "chest");
    Load(eSprite::Player, "player");
    Load(eSprite::Battery_Icon, "battery_icon");
    Load(eSprite::Goop, "goop");
    Load(eSprite::HallwayTile, "hallway_tile");
    Load(eSprite::Fragment, "Fragment");
    Load(eSprite::ExplosiveBarrel, "barrel");
    Load(eSprite::BlueShot, "blue_shot");
    Load(eSprite::Splat, "splat");
    Load(eSprite::Splat_fragment, "splat_fragment");
    Load(eSprite::Glass_fragment, "glass_fragment");
    Load(eSprite::Liquid_fragment, "liquid_fragment");
    Load(eSprite::Frog, "frog");
    Load(eSprite::RadFrog, "rad_frog");
    Load(eSprite::Mucus, "mucus");
    Load(eSprite::TeleportTile, "teleport_tile");
    //Load(eSprite::Playerbarsheet, "playerbarsheet");
    //Load(eSprite::Playerhealthbarsheet, "playerhealthbarsheet");
    //Load(eSprite::Playerenergybarsheet, "playerenergybarsheet");
    //Load(eSprite::Batterybarsheet, "batterybarsheet");
    //Load(eSprite::Playerbatterybarsheet, "playerbatterybarsheet");
    Load(eSprite::Page1, "page1");
    Load(eSprite::Page2, "page2");
    Load(eSprite::Page3, "page3");
    Load(eSprite::Page4, "page4");
    Load(eSprite::Page5, "page5");
    Load(eSprite::Pausemenu, "pausemenu");
    Load(eSprite::HealthPotion, "health_potion");
	Load(eSprite::EnergyPotion, "energy_potion");
    Load(eSprite::Bird, "bird");
    Load(eSprite::Feather, "feather");
    Load(eSprite::Tube, "boss_tube");
    Load(eSprite::Destroyed_tube, "destroyed_tube");
    Load(eSprite::Shop, "shop");
    Load(eSprite::Rocket, "rocket");
    Load(eSprite::Cage, "dog_cage");
    Load(eSprite::Dog, "dog");

	EndResourceUpload();
} //LoadImages
void CRenderer::DrawBox(const Vector2& center, float length) {
	// Implement the logic to draw a box from min to max with the given color
    //Get the four points
    Vector2 topLeft = Vector2(center.x - length, center.y + length);
    Vector2 topRight = Vector2(center.x + length, center.y + length);
    Vector2 bottomLeft = Vector2(center.x - length, center.y - length);
    Vector2 bottomRight = Vector2(center.x + length, center.y - length);

    //Draw the lines connecting all the points
    DrawLine(eSprite::Line, topLeft, topRight); ///<The top line
    DrawLine(eSprite::Line, bottomLeft, bottomRight); ///<The bottom line
    DrawLine(eSprite::Line, topLeft, bottomLeft); ///<The left line
    DrawLine(eSprite::Line, topRight, bottomRight); ///<The right line
}

/*  TODO: fix this to work with box2d 
void CRenderer::DrawCShapeBox(b2AABB box) {
    Vector2 topLeft = box.GetTopLeft();
    Vector2 bottomRight = box.GetBottomRt();
    Vector2 topRight = Vector2(bottomRight.x, topLeft.y);
    Vector2 bottomLeft = Vector2(topLeft.x, bottomRight.y);


    //Draw the lines connecting all the points
    DrawLine(eSprite::GreenLine, topLeft, topRight); ///<The top line
    DrawLine(eSprite::GreenLine, bottomLeft, bottomRight); ///<The bottom line
    DrawLine(eSprite::GreenLine, topLeft, bottomLeft); ///<The left line
    DrawLine(eSprite::GreenLine, topRight, bottomRight); ///<The right line
}
*/

void CRenderer::DrawRectangle(const Vector2& position, float width, float height, float scale) {
    // Adjust the position based on the scale to ensure proper placement
    float scaledWidth = width * scale;
    float scaledHeight = height * scale;

    // Get the four points for the rectangle
    Vector2 topLeft = Vector2(position.x - scaledWidth / 2, position.y + scaledHeight / 2);
    Vector2 topRight = Vector2(position.x + scaledWidth / 2, position.y + scaledHeight / 2);
    Vector2 bottomLeft = Vector2(position.x - scaledWidth / 2, position.y - scaledHeight / 2);
    Vector2 bottomRight = Vector2(position.x + scaledWidth / 2, position.y - scaledHeight / 2);

    // Draw the lines connecting all the points to form the rectangle with a default color (e.g., White)
    DrawLine(eSprite::Line, topLeft, topRight);     // Top line
    DrawLine(eSprite::Line, bottomLeft, bottomRight); // Bottom line
    DrawLine(eSprite::Line, topLeft, bottomLeft);    // Left line
    DrawLine(eSprite::Line, topRight, bottomRight);  // Right line
}


void CRenderer::DrawScreenRectangle(const Vector2& position, float width, float height, const Vector4& color) {
    // Store current camera position
    Vector3 oldCameraPos = GetCameraPos();

    // Temporarily move camera to origin for screen space drawing
    SetCameraPos(Vector3::Zero);

    // Calculate the corners of the rectangle
    float scaledWidth = width;
    float scaledHeight = height;

    Vector2 topLeft = Vector2(position.x - scaledWidth / 2, position.y + scaledHeight / 2);
    Vector2 topRight = Vector2(position.x + scaledWidth / 2, position.y + scaledHeight / 2);
    Vector2 bottomLeft = Vector2(position.x - scaledWidth / 2, position.y - scaledHeight / 2);
    Vector2 bottomRight = Vector2(position.x + scaledWidth / 2, position.y - scaledHeight / 2);

    // Draw the rectangle outline using lines
    DrawLine(eSprite::Line, topLeft, topRight);     // Top line
    DrawLine(eSprite::Line, bottomLeft, bottomRight); // Bottom line
    DrawLine(eSprite::Line, topLeft, bottomLeft);    // Left line
    DrawLine(eSprite::Line, topRight, bottomRight);  // Right line

    // Restore camera position
    SetCameraPos(oldCameraPos);
}

void CRenderer::DrawHealth(const Vector2& position, float width, float height, const Vector4& color) {
    // Store current camera position
    Vector3 oldCameraPos = GetCameraPos();

    // Temporarily move camera to origin for screen space drawing
    SetCameraPos(Vector3::Zero);

    // Calculate the corners of the rectangle
    float scaledWidth = width;
    float scaledHeight = height;

    Vector2 topLeft = Vector2(position.x - scaledWidth / 2, position.y + scaledHeight / 2);
    Vector2 topRight = Vector2(position.x + scaledWidth / 2, position.y + scaledHeight / 2);
    Vector2 bottomLeft = Vector2(position.x - scaledWidth / 2, position.y - scaledHeight / 2);
    Vector2 bottomRight = Vector2(position.x + scaledWidth / 2, position.y - scaledHeight / 2);

    // Draw the rectangle outline using lines
    DrawLine(eSprite::RedLine, topLeft, topRight);     // Top line
    DrawLine(eSprite::RedLine, bottomLeft, bottomRight); // Bottom line
    DrawLine(eSprite::RedLine, topLeft, bottomLeft);    // Left line
    DrawLine(eSprite::RedLine, topRight, bottomRight);  // Right line

    // Restore camera position
    SetCameraPos(oldCameraPos);
}

void CRenderer::DrawHealth(const Vector2& startPos, float width, float length) {
    LSpriteDesc2D d; //sprite descriptor for line sprite
    d.m_nSpriteIndex = (UINT)eSprite::RedLine; //line sprite index

    Vector2 rightSpot = startPos;
    rightSpot.x += length;

    const Vector2 dv = startPos - rightSpot; //vector from p1 to p0
    d.m_fRoll = (3.141592653589793f )/2; //orientation angle

    const float w = GetWidth(eSprite::Line); //width of line sprite

    if (m_eRenderMode == eSpriteMode::Batched2D ||
        m_eRenderMode == eSpriteMode::Unbatched2D)
    {
        d.m_fXScale = dv.Length() / w;
        d.m_fYScale = width / w;
        d.m_vPos = 0.5f * (startPos + rightSpot);
        Draw(&d); //draw stretched line
    } //if
}

void CRenderer::DrawEnergy(const Vector2& position, float width, float height, const Vector4& color) {
    // Store current camera position
    Vector3 oldCameraPos = GetCameraPos();

    // Temporarily move camera to origin for screen space drawing
    SetCameraPos(Vector3::Zero);

    // Calculate the corners of the rectangle
    float scaledWidth = width;
    float scaledHeight = height;

    Vector2 topLeft = Vector2(position.x - scaledWidth / 2, position.y + scaledHeight / 2);
    Vector2 topRight = Vector2(position.x + scaledWidth / 2, position.y + scaledHeight / 2);
    Vector2 bottomLeft = Vector2(position.x - scaledWidth / 2, position.y - scaledHeight / 2);
    Vector2 bottomRight = Vector2(position.x + scaledWidth / 2, position.y - scaledHeight / 2);

    // Draw the rectangle outline using lines
    DrawLine(eSprite::BlueLine, topLeft, topRight);     // Top line
    DrawLine(eSprite::BlueLine, bottomLeft, bottomRight); // Bottom line
    DrawLine(eSprite::BlueLine, topLeft, bottomLeft);    // Left line
    DrawLine(eSprite::BlueLine, topRight, bottomRight);  // Right line

    // Restore camera position
    SetCameraPos(oldCameraPos);
}

void CRenderer::DrawSphere(const Vector2& center, float radius, const Color& color) {
	// Implement the logic to draw a sphere with the given center and radius with the given color
}


float CRenderer::MeasureTextWidth(const wchar_t* text) {
    //Make sure the font is real
    if (m_pFont == nullptr) {
        return 0.0f;
    }


    //Get the bounds using the fun font method
    RECT bounds = m_pFont->MeasureDrawBounds(text, XMFLOAT2(0.0f, 0.0f));
    //Return the width
    return static_cast<float>(bounds.right - bounds.left);
}

//Returns a font scale so it can fit within a certain box constraint
float CRenderer::GetTextScale(float constraintWidth, float constraintHeight, wstring text) {
    Vector2 textSize = m_pFont->MeasureString(text.c_str());
    float scaleWidth = constraintWidth / textSize.x;
    float scaleHeight = constraintHeight / textSize.y;
    return std::fmin(scaleWidth, scaleHeight);
}

void CRenderer::DrawScreenTextScaled(const wchar_t* text, const Vector2& p, float scale, XMVECTORF32 color) {
    if (m_pFont == nullptr) {
        return;
    }

    //Draw the string with the scale
    m_pFont->DrawString(m_pSpriteBatch.get(), text, p, color, 0.0f, Vector2::Zero, scale);
}
