#pragma once
#include <Component.h>
#include "Common.h"
#include <Settings.h>
#include "Object.h"

class ParticleManager :
    public LComponent,
    public CCommon,
    public LSettings
{
public:
    ParticleManager();
    void PlayExplosion(const Vector2 center, float radius);
    void PlaySplat(const Vector2 center);
    void PlayTubeExplode(const Vector2 center);
};

class Decal : public CObject {
public:
    Decal(float lifetime, eSprite t, Vector2 pos);
    void move();
    void createShape();
private:
    float timeEnd;
    float timeStart;
    float fadeStart;
};