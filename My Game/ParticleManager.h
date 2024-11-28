#pragma once
#include <Component.h>
#include "Common.h"
#include <Settings.h>

class ParticleManager :
    public LComponent,
    public CCommon,
    public LSettings
{
public:
    ParticleManager();
    void PlayExplosion(const Vector2 center, float radius);
};

