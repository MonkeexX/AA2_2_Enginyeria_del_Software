#include "Object.h"
#include "RotatingLog.h"

class Apple : public Object
{
	int points;
	bool collected;

public:
	void Collect();
	void OnCollidionEnter(Object* other);
};