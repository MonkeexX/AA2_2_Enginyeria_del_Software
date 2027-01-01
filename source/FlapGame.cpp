#include "FlapGame.h"
#include "InputManager.h"
#include "RenderManager.h"

#include <algorithm>
#include <cstdlib>

static const float SCROLL_SPEED = 180.f, CEILING = 12.f, FLOOR = 988.f;

void FlapGame::Start()
{
	MiniGame::Start();
	std::srand(static_cast<unsigned int>(SDL_GetTicks()));

	player.Reset();
	spawner.Reset();
	obstacles.clear();
	obstacles.push_back(spawner.Spawn(350.f));
	lastTime = SDL_GetTicks();
	started = false;
}

void FlapGame::Update()
{
	// El bucle no té límit de FPS: cal delta time
	const Uint64 now = SDL_GetTicks();
	const float dt = std::min((now - lastTime) / 1000.f, 0.05f);
	lastTime = now;

	if (IM->GetEvent(SDLK_P, DOWN))
	{
		if (state == GameState::PAUSE) Resume();
		else Pause();
	}

	// Provisional: R reinicia fins que tinguis la pantalla FINISH
	if (state == GameState::FINISH && IM->GetEvent(SDLK_R, DOWN))
		Start();

	if (state != GameState::GAMEPLAY)
		return;

	if (IM->GetEvent(SDLK_SPACE, DOWN))
	{
		player.Jump();
		started = true;
	}

	// No cau fins al primer salt
	if (!started)
		return;

	player.Update(dt);
	UpdateObstacles(dt);
	CheckGameOver();
}

void FlapGame::UpdateObstacles(float dt)
{
	const float dx = (SCROLL_SPEED + player.GetBoost()) * dt;

	for (FlapObstacle& obstacle : obstacles)
		obstacle.Move(dx);

	if (obstacles.back().GetX() < RM->WINDOW_WIDTH)
		obstacles.push_back(spawner.Spawn(obstacles.back().GetX()));

	if (obstacles.front().GetX() + FlapObstacle::WIDTH < 0.f)
		obstacles.erase(obstacles.begin());
}

void FlapGame::CheckGameOver()
{
	const SDL_FRect bounds = player.GetBounds();

	if (bounds.y <= CEILING || bounds.y + bounds.h >= FLOOR)
	{
		Finish();
		return;
	}

	for (FlapObstacle& obstacle : obstacles)
	{
		if (obstacle.Collides(bounds))
		{
			Finish();
			return;
		}

		if (obstacle.CheckPassed(bounds.x))
			AddScore(1.f);
	}

	if (GetScore() >= 30.f)
		Finish();
}

void FlapGame::Render()
{
	SDL_Renderer* renderer = RM->GetRenderer();

	SDL_SetRenderDrawColor(renderer, 90, 25, 150, 255);
	SDL_RenderClear(renderer);

	for (const FlapObstacle& obstacle : obstacles)
		obstacle.Render(renderer);

	const SDL_FRect ceiling = { 0.f, 0.f, 564.f, CEILING };
	const SDL_FRect floor = { 0.f, FLOOR, 564.f, 1000.f - FLOOR };
	SDL_SetRenderDrawColor(renderer, 235, 105, 135, 255);
	SDL_RenderFillRect(renderer, &ceiling);
	SDL_RenderFillRect(renderer, &floor);

	player.Render(renderer);

	SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
	SDL_SetRenderScale(renderer, 8.f, 8.f);
	SDL_RenderDebugTextFormat(renderer, 30.f, 8.f, "%d", static_cast<int>(GetScore()));
	SDL_SetRenderScale(renderer, 1.f, 1.f);
}