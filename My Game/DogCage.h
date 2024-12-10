#pragma once
#include "Object.h"
class DogCage :
    public CObject
{
public:
	DogCage(const Vector2& pos);
	void move();
	void createShape();

private:
	float lastBark = 0;
};

