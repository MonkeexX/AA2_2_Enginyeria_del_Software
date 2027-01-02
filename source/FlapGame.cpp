#include "FlapGame.h"
#include "InputManager.h"
#include "RenderManager.h"
#include "SceneManager.h"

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


	if (state == GameState::FINISH)
	{
		const SDL_FRect continueButton = {
			150.f, 650.f, 264.f, 70.f
		};

		const float mouseX = IM->GetMouseX();
		const float mouseY = IM->GetMouseY();

		const bool hover =
			mouseX >= continueButton.x &&
			mouseX <= continueButton.x + continueButton.w &&
			mouseY >= continueButton.y &&
			mouseY <= continueButton.y + continueButton.h;

		if (hover && IM->GetLeftClick())
		{
			SM.SetNextScene("Ranking");
		}

		return;
	}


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
		finishStartTime = SDL_GetTicks();
		displayedScore = 0;
		Finish();
		return;
	}

	for (FlapObstacle& obstacle : obstacles)
	{
		if (obstacle.Collides(bounds))
		{
			finishStartTime = SDL_GetTicks();
			displayedScore = 0;
			Finish();
			return;
		}

		if (obstacle.CheckPassed(bounds.x))
			AddScore(1.f);
	}

	if (GetScore() >= 30.f)
	{
		finishStartTime = SDL_GetTicks();
		displayedScore = 0;
		Finish();
	}	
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

	if (state == GameState::FINISH)
	{
		// Calcular el progreso de la animación
		const Uint64 elapsed = SDL_GetTicks() - finishStartTime;
		const float progress = std::min(elapsed / 1000.f, 1.f);

		// Actualizar la puntuación mostrada
		displayedScore = static_cast<int>(GetScore() * progress);

		// Activar transparencia
		SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

		// Oscurecer el escenario sin ocultarlo
		SDL_SetRenderDrawColor(renderer, 0, 0, 0, 190);

		const SDL_FRect overlay = {
			0.f, 0.f,
			static_cast<float>(RM->WINDOW_WIDTH),
			static_cast<float>(RM->WINDOW_HEIGHT)
		};

		SDL_RenderFillRect(renderer, &overlay);

		// Título GAME OVER
		SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
		SDL_SetRenderScale(renderer, 5.f, 5.f);

		SDL_RenderDebugTextFormat(
			renderer,
			12.f, 45.f,
			"GAME OVER"
		);

		// Puntuación final
		SDL_SetRenderScale(renderer, 3.f, 3.f);

		SDL_RenderDebugTextFormat(
			renderer,
			17.f, 90.f,
			"SCORE: %d",
			displayedScore
		);

		// Botón CONTINUAR
		const SDL_FRect continueButton = {
			150.f, 650.f, 264.f, 70.f
		};

		// Comprobar si el ratón está encima
		const float mouseX = IM->GetMouseX();
		const float mouseY = IM->GetMouseY();

		const bool hover =
			mouseX >= continueButton.x &&
			mouseX <= continueButton.x + continueButton.w &&
			mouseY >= continueButton.y &&
			mouseY <= continueButton.y + continueButton.h;

		// Cambiar el color al pasar el ratón
		if (hover)
			SDL_SetRenderDrawColor(renderer, 180, 90, 220, 255);
		else
			SDL_SetRenderDrawColor(renderer, 110, 50, 160, 255);

		SDL_SetRenderScale(renderer, 1.f, 1.f);

		SDL_RenderFillRect(renderer, &continueButton);

		// Texto del botón
		SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
		SDL_SetRenderScale(renderer, 3.f, 3.f);

		SDL_RenderDebugTextFormat(
			renderer,
			45.f, 222.f,
			"CONTINUAR"
		);

		SDL_SetRenderScale(renderer, 1.f, 1.f);

		// Restaurar configuración del renderer
		SDL_SetRenderScale(renderer, 1.f, 1.f);
		SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
	}
}