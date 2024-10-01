#include "TestEnemy.h"
#include "ComponentIncludes.h"

TestEnemy::TestEnemy(const Vector2& pos)
    : AbstractEnemy(25, 5, 150, pos, eSprite::LogoSprite, 5, moveType::Stationary) {
    m_fXScale = 0.45;
    m_fYScale = 0.45;
}
