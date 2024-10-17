/// \file Renderer.cpp
/// \brief Code for the renderer class CRenderer.

#include "Renderer.h"
#include "ComponentIncludes.h"
#include "Abort.h"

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

	Load(eSprite::LogoSprite, "logo");
	Load(eSprite::Ball, "ball");

	EndResourceUpload();
} //LoadImages
void CRenderer::DrawBox(const Vector2& min, const Vector2& max, const Color& color) {
	// Implement the logic to draw a box from min to max with the given color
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


