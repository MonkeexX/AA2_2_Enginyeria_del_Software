#include "Object.h"

class ObstacleSpawner : public Object
{
	float spawnInterval, elapsedTime, difficulty;

public:
	void Update();
	void SpawnObstacle();
	void CalculateDifficulty();
};