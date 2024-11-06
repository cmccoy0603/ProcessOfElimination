#include "WallShape.h"

WallShape::WallShape(const Vector2& pos) : CObject(eSprite::NoSprite, pos) {
	team = NEUTRAL;
}//constructor

WallShape::~WallShape() {
} //destructor
