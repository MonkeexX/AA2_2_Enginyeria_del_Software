#include "Object.h"
#include "RotatingLog.h"

class Knife : public Object
{
	float speed;
	bool isAttached;

public:
	void Update();
	void Throw();
	void AttachToLog(RotatingLog* log);
	void OnCollisionEnter(Object* other);
};