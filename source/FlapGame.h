#pragma once
#include "MiniGame.h"
#include "FlapPlayer.h"
#include "FlapObstacle.h"
#include "ObstacleSpawn.h"
#include <SDL3/SDL.h>
#include <vector>

class FlapGame : public MiniGame
{
	FlapPlayer player;
	std::vector<FlapObstacle> obstacles;
	ObstacleSpawner spawner;
	Uint64 lastTime = 0;
	bool started = false;

	void UpdateObstacles(float dt);
	void CheckGameOver();

public:
	void Start() override;
	void Update() override;
	void Render() override;
};