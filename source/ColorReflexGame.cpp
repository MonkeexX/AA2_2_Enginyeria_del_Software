#include "ColorReflexGame.h"
#include "InputManager.h"

#include <cstdlib>

void ColorReflexGame::StartNextRound()
{
	if (roundsCompleted >= 5)
	{
		Finish();
		return;
	}

	waitingTime = true;

	// Espera aleatoria entre 1 y 3 segundos
	waitTime = static_cast<float>(1000 + std::rand() % 2001);

	elapsedTime = 0.0f; 
	phaseStartTime = SDL_GetTicks();

	background.ResetColor();
}

ColorReflexGame::ColorReflexGame()
	: reactionTime(0.0f),
	waitTime(0.0f),
	elapsedTime(0.0f),
	waitingTime(true),
	previousClick(false),
	clickedThisFrame(false),
	roundsCompleted(0),
	phaseStartTime(0),
	reactionStartTime(0)
{
	srand(static_cast<unsigned int>(SDL_GetTicks()));
}

void ColorReflexGame::Start()
{
	MiniGame::Start();

	reactionTime = 0.0f;
	elapsedTime = 0.0f;
	roundsCompleted = 0;

	previousClick = IM->GetLeftClick();
	clickedThisFrame = false;

	background.ResetColor();

	StartNextRound();
}

void ColorReflexGame::Update()
{
	if (state != GameState::GAMEPLAY)
	{
		return;
	}

	Uint64 currentTime = SDL_GetTicks();

	bool currentClick = IM->GetLeftClick();

	clickedThisFrame = currentClick && !previousClick;
	previousClick = currentClick;

	CheckReaction();

	if (state != GameState::GAMEPLAY)
		return;

	if (waitingTime)
	{
		elapsedTime = static_cast<float>(
			currentTime - phaseStartTime
			);

		if (elapsedTime >= waitTime)
		{
			ChangeColor();
			waitingTime = false;
			reactionStartTime = SDL_GetTicks();
		}
	}

	UpdateHUD();
}

void ColorReflexGame::ChangeColor()
{
	background.ChangeColor();
}

void ColorReflexGame::CheckReaction()
{
	if (!clickedThisFrame)
		return;

	if (waitingTime)
	{
		// Clic anticipado: ronda fallida
		roundsCompleted++;
		StartNextRound();
	}
	else
	{
		RegisterReaction();
	}
}

void ColorReflexGame::RegisterReaction()
{
	Uint64 currentTime = SDL_GetTicks();

	reactionTime = static_cast<float>(
		currentTime - reactionStartTime
		);

	// Cuanto mas rápida sea la reacción, mayor será la puntuación
	float points = 1000.0f - reactionTime;

	if (points < 0.0f)
		points = 0.0f;

	AddScore(points);

	roundsCompleted++;

	StartNextRound();
}

void ColorReflexGame::UpdateHUD()
{
	// El HUD se implementará posteriormente.
}

void ColorReflexGame::Render()
{
	background.Render();
}