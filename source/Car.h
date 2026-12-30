#include "Object.h"

class Car : public Object
{
	float positionX, positionY, spped;
	bool lookingRight;

public:
	Car(float positionX, float positionY, bool lookingRight, float speed);
	void Update();
	bool CheckBounds();
	virtual void Move() = 0;
};