#pragma once
#include <SDL3/SDL.h>

class FlapPlayer
{
	float y = 0.f, velocityY = 0.f, boost = 0.f, angle = 0.f;

public:
	static constexpr float X = 160.f, SIZE = 36.f;

	void Reset();
	void Jump();
	void Update(float dt);
	void Render(SDL_Renderer* renderer) const;

	float GetBoost() const { return boost; }
	SDL_FRect GetBounds() const { return { X, y, SIZE, SIZE }; }
};
