#include "Object.h"
#include "FlapPlayer.h"

class FlapObstacle : public Object
{
	float gapPosition, gapSize, speed;
	bool passed;
public:
	void Update();
	bool CheckPassed(FlapPlayer* player);
};