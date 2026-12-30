#pragma once
#include "BaseObject.h"
#include "BallPlayer.h"

class MovingObstacle : public BaseObject
{
	float velocityX, velocityY;

public:
	void ModifyPosition(float dt);
	void ReactToCollision(BallPlayer player) override;
};