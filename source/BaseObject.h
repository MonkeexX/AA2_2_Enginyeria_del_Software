#pragma once
#include "Object.h"
#include "BallPlayer.h"

class BaseObject : public Object
{
	float positionX, positionY;

public:
	bool CheckCollision(BallPlayer player);
	virtual void ReactToCollision(BallPlayer player) = 0;
};