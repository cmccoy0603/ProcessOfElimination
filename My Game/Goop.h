#pragma once
#include "Object.h"

class Goop : public CObject
{
public:
	Goop(const Vector2& position);
	void createShape();
protected:
	void CollisionResponse(CObject*);
};

