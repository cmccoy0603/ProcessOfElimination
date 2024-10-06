#pragma once

#include "AbstractEnemy.h"
#include "GameDefines.h"

class TestEnemy : public AbstractEnemy {
public:
    TestEnemy(const Vector2& position);
     virtual void CollisionResponse(const Vector2& norm, float d, CObject* pObj) override;
     Vector2 getHitboxSize() const override;
protected:

private: 
    void CalculateBoundingBox();
    BoundingBox m_boundingBox;
};