#pragma once
#include "BaseObject.h"
#include "BallPlayer.h"

class RotatingObstacle : public BaseObject
{
	float angle, angularVelocity;

public:
	void ModifyRotation(float dt);
	void ReactToCollision(BallPlayer player) override;
};