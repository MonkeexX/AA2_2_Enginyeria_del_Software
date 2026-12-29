#include "Object.h"

class RotatingLog : public Object
{
	float rotatingSpeed;
	int rotatingDirection;

public:
	void Update();
	void ChangeRotation();
	float GetROtationSpeed();
};