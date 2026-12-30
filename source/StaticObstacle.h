#pragma once
#include "BaseObject.h"
#include "BallPlayer.h"

class StaticObject : public BaseObject
{
public:
	void ReactToCollision(BallPlayer player) override;
};