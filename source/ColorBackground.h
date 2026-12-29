#include "Object.h"

class ColorBackground : public Object
{
protected:
	SDL_Color color;

public:
	void ChangeColor();
	SDL_Color GetColor();
	void Render();
};