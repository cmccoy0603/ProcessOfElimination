/// \file Renderer.h 
/// \brief Interface for the renderer class CRenderer.

#pragma once

#include "GameDefines.h"
#include "SpriteRenderer.h"
#include "box2d/box2d.h"

using namespace std;

/// \brief The renderer.
///
/// CRenderer handles the game-specific rendering tasks, relying on
/// the base class to do all of the actual API-specific rendering.

class CRenderer : public LSpriteRenderer {
public:
    CRenderer(); ///< Constructor.

    void LoadImages(); ///< Load images.
    
    void DrawBox(const Vector2& center, float length);
    void DrawRectangle(const Vector2& position, float width, float height, float scale);
    void DrawHealth(const Vector2& position, float width, float height, const Vector4& color);
    void DrawHealth(const Vector2& startPos, float width, float length);
    void DrawEnergy(const Vector2& position, float width, float height, const Vector4& color);
    void DrawScreenRectangle(const Vector2& position, float width, float height, const Vector4& color);
    void DrawSphere(const Vector2& center, float radius, const Color& color);

    //void DrawCShapeBox(b2AABB);   //TODO: fix this to work with box2d
    void DrawScreenTextScaled(const wchar_t* text, const Vector2& p, float scale, XMVECTORF32 color = Colors::Black);

    float MeasureTextWidth(const wchar_t* text);
    float GetTextScale(float constraintWidth, float constraintHeight, wstring text);
}; //CRenderer