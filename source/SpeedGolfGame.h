#pragma once
#include "MiniGame.h"
#include "BallPlayer.h"
#include "BaseCollideableObject.h"
#include <vector>

class SpeedGolfGame : public MiniGame
{
	BallPlayer ball;
	std::vector<BaseCollideableObject*> collideableObjects;

public:
	void Update();
	void UpdateHUD();
};