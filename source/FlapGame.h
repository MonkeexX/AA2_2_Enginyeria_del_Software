#include "MiniGame.h"
#include "FlapPlayer.h"
#include "FlapObstacle.h"
#include "ObstacleSpawn.h"
#include <vector>

class FlapGame : public Minigame
{
	float difficulty;
	int obstaclesPassed;
	FlapPlayer player;
	std::vector<FlapObstacle> obstacles;
	ObstacleSpawner Spawner;

public:
	void Update();
	void SpawnObstacle();
	void CheckGameOver();
	void UpdateHUD();
};