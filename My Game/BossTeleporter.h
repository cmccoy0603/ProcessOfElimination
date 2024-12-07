#pragma once

#include "Object.h"

class BossTeleporter : public CObject
{
public:
	BossTeleporter(const Vector2& pos);
	void move();
	void createShape();
	bool isBoss = true;
private:
	float interactRadius = 50;
};

