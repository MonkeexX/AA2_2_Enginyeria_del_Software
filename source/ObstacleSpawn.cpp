#include "ObstacleSpawn.h"
#include <algorithm>
#include <cstdlib>

void ObstacleSpawner::Reset()
{
	spawned = 0;
	lastGapY = 380.f;
}

FlapObstacle ObstacleSpawner::Spawn(float previousX)
{
	float difficulty = CalculateDifficulty();

	const float distance = 360.f - 90.f * difficulty + std::rand() % 40;
	const float gapSize = 270.f - 90.f * difficulty;

	// El forat no salta massa respecte a l'anterior, perquè sempre sigui superable
	const int maxStep = 120 + static_cast<int>(100 * difficulty);
	const float step = static_cast<float>(std::rand() % (2 * maxStep + 1) - maxStep);
	lastGapY = std::max(100.f, std::min(lastGapY + step, 900.f - gapSize));

	spawned++;
	return FlapObstacle(previousX + distance, lastGapY, gapSize);
}
