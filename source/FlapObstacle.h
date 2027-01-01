#pragma once
#include <SDL3/SDL.h>

class FlapObstacle
{
	float x, gapY, gapSize;	// gapY = vora superior del forat
	bool passed = false;

public:
	static constexpr float WIDTH = 70.f;

	FlapObstacle(float x, float gapY, float gapSize) : x(x), gapY(gapY), gapSize(gapSize) {}

	void Move(float dx) { x -= dx; }
	bool Collides(const SDL_FRect& player) const;
	bool CheckPassed(float playerX);	// true només el primer cop
	void Render(SDL_Renderer* renderer) const;

	float GetX() const { return x; }
	float GetGapY() const { return gapY; }

private:
	SDL_FRect Top() const { return { x, 0.f, WIDTH, gapY }; }
	SDL_FRect Bottom() const { return { x, gapY + gapSize, WIDTH, 1000.f - gapY - gapSize }; }
};
