#pragma once

#include "Object.h"
#include "GameDefines.h"
#include "box2d/box2d.h"

class PathSensor :
    public CObject,
    public CCommon  // Only LivingEntity inherits from CCommon 
{
public:
    PathSensor(const Vector2& position, bool isVert);

    void createShape();
protected:
    virtual void CollisionResponse(CObject*);
private:
    bool isVert = false;
};