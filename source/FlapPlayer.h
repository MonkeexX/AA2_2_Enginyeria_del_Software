#include "Object.h"

class FlapPlayer : public Object
{
	float jumpForce, gravity;

public:
	void Jump();
	void Update();
	void OnCollisionEnter(Object* other);
};