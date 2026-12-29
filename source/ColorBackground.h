#pragma once

#include "Object.h"

class ColorBackground : public Object
{
protected:
	SDL_Color color;

public:
	ColorBackground();

	void ChangeColor();
	void ResetColor();
	SDL_Color GetColor();

	void Render() override;
};