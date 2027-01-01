#include "FlapObstacle.h"

bool FlapObstacle::Collides(const SDL_FRect& player) const
{
	const SDL_FRect top = Top(), bottom = Bottom();
	return SDL_HasRectIntersectionFloat(&player, &top) || SDL_HasRectIntersectionFloat(&player, &bottom);
}

bool FlapObstacle::CheckPassed(float playerX)
{
	if (passed || x + WIDTH >= playerX)
		return false;

	passed = true;
	return true;
}

void FlapObstacle::Render(SDL_Renderer* renderer) const
{
	const SDL_FRect top = Top(), bottom = Bottom();
	SDL_SetRenderDrawColor(renderer, 235, 105, 135, 255);
	SDL_RenderFillRect(renderer, &top);
	SDL_RenderFillRect(renderer, &bottom);
}
