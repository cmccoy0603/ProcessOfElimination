#pragma once
#include <Component.h>
#include "Common.h"
#include "box2d/box2d.h"
#include "Object.h"

class WallShape:
    public CObject
{

private:
    //CCompoundShape* m_pWall;

public:
    WallShape(const Vector2& pos); ///< Constructor.
    ~WallShape(); ///< Destructor.

}; //CFlipper

