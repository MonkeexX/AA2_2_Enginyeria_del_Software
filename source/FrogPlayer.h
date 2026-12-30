#include "Object.h"

class FrogPlayer : public Object
{
	float positionX, positionY;
	int lookingDirection;

public:
	void Update();
	void Move();
	bool CollidedWithCar();
	void Die()
};