#pragma once
#include "Object.h"

class BallPlayer : public Object
{
	float positionX, positionY, mouseX, mouseY, velocityX, velocityY, angle, throwingForce;
	bool clicked, isMoving;
	
public:
	void Update();
	void OnClick();
	void DraggingBall();
	void Shoot();
};