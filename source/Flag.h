#pragma once
#include "BaseObject.h"
#include "BallPlayer.h"

class Flag : public BaseObject
{
public:
	void ReactToCollision(BallPlayer player) override;
};