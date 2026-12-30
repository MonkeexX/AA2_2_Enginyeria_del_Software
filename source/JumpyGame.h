#include "MiniGame.h"
#include "Car.h"
#include "FrogPlayer.h"
#include <vector>

class JumpyGame : public MiniGame
{
	float distanceBetweenCars;
	int wave;
	std::vector<Car> cars;
	FrogPlayer frog;

public:
	void Update();
	void SpawnCars(int wave);
	void CheckGameOver();
	void RemoveCar();
	void UpdateHUD();
};