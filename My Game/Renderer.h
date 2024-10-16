/// \file Renderer.h 
/// \brief Interface for the renderer class CRenderer.

#pragma once

#include "GameDefines.h"
#include "SpriteRenderer.h"

/// \brief The renderer.
///
/// CRenderer handles the game-specific rendering tasks, relying on
/// the base class to do all of the actual API-specific rendering.

class CRenderer : public LSpriteRenderer {
public:
    CRenderer(); ///< Constructor.

    void LoadImages(); ///< Load images.
    void DrawBox(const Vector2& min, const Vector2& max, const Color& color);
    void DrawSphere(const Vector2& center, float radius, const Color& color);

    float MeasureTextWidth(const wchar_t* text);
}; //CRenderer