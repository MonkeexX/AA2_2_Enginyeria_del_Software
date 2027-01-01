#pragma once
#include "FlapObstacle.h"
#define MAXSPAWNED 30.0f

class ObstacleSpawner
{
	int spawned = 0;
	float lastGapY = 380.f;
	float CalculateDifficulty()
	{
		float percentage = spawned / MAXSPAWNED;
		if (percentage < 1.0f)
		{
			return percentage;
		}
		return 1.0f;
	}

public:
	void Reset();
	FlapObstacle Spawn(float previousX);
};